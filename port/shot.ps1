# port/shot.ps1: run xg2.exe from port\run for a while and save a screenshot of its window (developer check).
#   powershell -File port\shot.ps1 [-Seconds 15] [-Out port\run\shot.png] [-Keep 0] [-Count 1 -Every 5]
# Captures only the game window's own contents (PrintWindow), never whatever else is on screen.
# -Count N takes N shots, -Every seconds apart, named shot_1.png, shot_2.png, ... next to -Out.
param([int]$Seconds = 15, [string]$Out = "$PSScriptRoot\run\shot.png", [int]$Keep = 0, [int]$Count = 1,
      [int]$Every = 5)
Add-Type -AssemblyName System.Drawing
Add-Type @"
using System;
using System.Runtime.InteropServices;
public static class Win {
  [StructLayout(LayoutKind.Sequential)] public struct RECT { public int L, T, R, B; }
  [DllImport("user32.dll")] public static extern bool GetClientRect(IntPtr h, out RECT r);
  [DllImport("user32.dll")] public static extern bool PrintWindow(IntPtr h, IntPtr hdc, uint flags);
}
"@
Push-Location "$PSScriptRoot\run"
Remove-Item err.txt -ErrorAction SilentlyContinue
$p = Start-Process -FilePath "$PSScriptRoot\build64\Release\xg2.exe" -PassThru -NoNewWindow -RedirectStandardError err.txt -RedirectStandardOutput out.txt
Start-Sleep $Seconds
if ($p.HasExited) { "exited early"; Pop-Location; exit 1 }
$p.Refresh()
$h = $p.MainWindowHandle
for ($n = 1; $n -le $Count; $n++) {
    if ($p.HasExited) { "exited before shot $n"; break }
    $r = New-Object Win+RECT
    [Win]::GetClientRect($h, [ref]$r) | Out-Null
    $bmp = New-Object System.Drawing.Bitmap ([Math]::Max(1, $r.R - $r.L)), ([Math]::Max(1, $r.B - $r.T))
    $g = [System.Drawing.Graphics]::FromImage($bmp)
    $hdc = $g.GetHdc()
    [Win]::PrintWindow($h, $hdc, 3) | Out-Null  # PW_CLIENTONLY | PW_RENDERFULLCONTENT (works for DirectX windows)
    $g.ReleaseHdc($hdc)
    $file = if ($Count -gt 1) { [IO.Path]::Combine([IO.Path]::GetDirectoryName($Out), "shot_$n.png") } else { $Out }
    $bmp.Save($file, [System.Drawing.Imaging.ImageFormat]::Png)
    "saved $file"
    if ($n -lt $Count) { Start-Sleep $Every }
}
if ($Keep -gt 0) { Start-Sleep $Keep }
if (-not $p.HasExited) { Stop-Process -Id $p.Id -Force }
Pop-Location
