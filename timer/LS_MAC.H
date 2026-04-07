#include <conio.h>
#include "My_Def.h"

#ifdef __cplusplus
 extern "C"
 {
#endif

  void SetBitPort	(int PortMask,byte BitMask);
  void ClrBitPort	(int PortMask,byte BitMask);
  void ClearIRQ	(void);
  void InitTmrInt	(void);
  void SetTimer	(int CtrlReg,byte Mode,int TmrReg,byte HighByte,byte LowByte);
  void StartADC  (void);
  void EnableInt (int IRQ_No );
  void DisableInt	(int IRQ_No	);
  void Gen_IRQ5 (void);

#ifdef __cplusplus
 }
#endif