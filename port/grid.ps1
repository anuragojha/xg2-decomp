# port/grid.ps1: put port\run\shot_1.png .. shot_N.png (from shot.ps1 -Count N) into one image, 3 per row.
#   powershell -File port\grid.ps1 [-Count 6] [-Out port\run\seq_grid.png]
param([int]$Count = 6, [string]$Out = "$PSScriptRoot\run\seq_grid.png")
Add-Type -AssemblyName System.Drawing
$rows = [Math]::Ceiling($Count / 3)
$img = New-Object System.Drawing.Bitmap 960, ($rows * 240)
$g = [System.Drawing.Graphics]::FromImage($img)
for ($i = 1; $i -le $Count; $i++) {
    $f = "$PSScriptRoot\run\shot_$i.png"
    if (-not (Test-Path $f)) { continue }
    $im = [System.Drawing.Image]::FromFile($f)
    $g.DrawImage($im, (($i - 1) % 3) * 320, [Math]::Floor(($i - 1) / 3) * 240, 320, 240)
    $im.Dispose()
}
$img.Save($Out, [System.Drawing.Imaging.ImageFormat]::Png)
"saved $Out"
