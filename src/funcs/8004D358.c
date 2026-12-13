extern s32 D_80090CFC;
extern s32 D_80090CF8;
extern u8 D_801A3000[];
void func_8004D358(void)
{
  int new_var;
  s32 v = D_80090CFC;
  new_var = !v;
  D_80090CF8 = (new_var) ? ((s32) D_801A3000) : (v);
}

