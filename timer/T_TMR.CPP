#include "main.hpp"
#include "Tmr_Ev.hpp"
#include "Tmr.hpp"
#include "Timer.hpp"

#include  "Int_disp.hpp"
#include  "Disr.hpp"

#include    <dos.h>
#include    <conio.h>
#include    <stdlib.h>

#include    "hard_def.h"
#include    "Ls_Mac.h"

clsTimer    SysTmr;

#if  __INT_EMU !=1
extern  byte IntMask;

extern "C"
{
 int Start ();
 int LS_Init (word,word);
 void LS_Stop ();
 void Gen_IRQ5 ();
 void DisableADC ();
}
#endif  __INT_EMU

class		clsChan
					: public clsDISR
{
		//ÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄ  ’¨¯ë    ÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄ
		public:
			uint   ChanCall;
		//ÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄ  „ ­­ë¥  ÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄ
		private:

		protected:
		//ÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄ  Œ¥â®¤ë  ÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄ
		private:
			virtual  eExitStyle  Service (uint,uint);

		protected:
		public:
						clsChan (clsIntDisp * Obs);
};

clsChan::
clsChan(clsIntDisp * Obs)
	: clsDISR (Obs),
		ChanCall (0)
{
}

eExitStyle clsChan::
Service    (uint,uint)
{
 ChanCall++;
 return ES_Normal;
}



struct	sRegModeADC				//	‘âàãªâãà  à¥£¨áâà  à¥¦¨¬ /¤ ­­ëå €–
{
	uint  	No				: 3;			//	®¬¥à ª ­ « 
	uint		Scale			: 1;			//	¥¦¨¬ ¢¢®¤  (1: -5..+5, 0: 0..+10)
	uint		Bits8_9		: 2;			//	‘â àè¨¥ ¡¨âë ¤ ­­ëå
	uint							: 1;			//	‚á¥£¤  0
	uint		Ready			: 1;			//	 §àï¤ ª®­æ  ¯à¥®¡à §®¢ ­¨ï
};





class clsADC:
						 public clsIntDisp
{
 public :
	 uint ADC_Call;
	 uint Values  [8];
	 clsADC ();
	 ~clsADC ();
//	eExitStyle Service (sAllReg *);
	uint			 Select (sAllReg *);
	void       Imit ();
};

clsADC ::
clsADC ()
	 : clsIntDisp (0x0B,FALSE),
		 ADC_Call (0)
{
 memset ((uint *) Values,0,sizeof(uint)*8);
#if  __INT_EMU!=1
 if (NOT LS_Init   (0x008F,DIVISOR))
				FatalError ("Undefined PC_LAB.");
#endif

}

clsADC ::
~clsADC ()
{
#if __INT_EMU !=1
 LS_Stop();
#else
#endif
}

void clsADC::
Imit ()
{
#if		__INT_EMU==1
	if ( IsEnabled () )					IntServer.Imit (GetIntNo ());
#endif		__INT_EMU
}

/*eExitStyle*/uint clsADC ::
/*Service*/ Select (sAllReg *)
{
#if __INT_EMU != 1
 disable ();
 sRegModeADC Reg;
 *((byte *) &Reg)= inp (ADC_R_MODE);

	uint No = Reg.No;
	if ( Reg.Ready )
	{
		inp (ADC_R_DATA);
		outp (i8259_OCR, SPC_EOI | ADC_IRQL);
		ADC_Call++;
		Values [No]++;
	}
	else IntServer.CallOrig (0x0B);
 enable ();
#else
 ADC_Call++;
#endif __INT_EMU

 return /*ES_Normal*/ No;
}


class clsTmr :
							 public clsTimeServ

{
 private:
			eExitStyle Service ();
 public :
			clsTmr (uint No, Boolean Call_Or);
 virtual word CheckIn   (eFunType Ft,clsTmrEvent & const Reg);
};

eExitStyle clsTmr::
Service ()
{
	eExitStyle  Ret = ES_Chain;
#if __INT_EMU !=1
	byte OCR_State;
	outport	(i8259_OCR,0x0B);
	OCR_State= inport (i8259_OCR);

	if ( OCR_State )
	{
		byte PlatIRQ =  inportb (0x22A);
		if ( PlatIRQ & 0x08)
		{
		 ClearIRQ ();
		 Ret = clsTimeServ::Service();
		 }
		}
		else   outportb (	i8259_OCR, SPC_EOI | TMR_IRQ  ) ;
#else
 Ret = clsTimeServ::Service();
#endif
 return Ret;
}

clsTmr::
clsTmr(uint No, Boolean Call_Or):
 clsTimeServ (No,FALSE, Call_Or)
{
 if (IsEnabled())
	{
	 PutMsg ("€ªâ¨¢ æ¨ï ¤® § ¢¥àè¥­¨ï ª®­áâàãªâ®à .\n");
	 Disable();
	}
}


word clsTmr ::
CheckIn   (eFunType Ft,clsTmrEvent & const Reg)
{
 word ident =  clsTimeServ::CheckIn(Ft,Reg);
 if (Fun.GetDim() == 1)
		{
#if __INT_EMU != 1
			Start ();
			DisableInt  (TMR_IRQ);
#endif
			if (NOT IsEnabled())
					clsISR::Enable();
			SysTmr.Start ();
		}
 return ident;
}


class clsTst :
							public clsTmrEvent
{
		public :
				int      Count;
				clsADC   *A;
				uint    No;
		public :
							 clsTst	(uint Interval);
 virtual void  Action   ();
};



clsTst ::
clsTst	(uint Interval)
					: clsTmrEvent (Interval),
						Count (0)
{
}

void clsTst ::
Action ()
{
 Count++;

#if __INT_EMU !=1
 disable   ();
 outportb  (ADC_R_MODE,No);
 StartADC  ();
 enable    ();
#else
 A->Imit();
#endif __INT_EMU
}



void
main ()
{
 clrscr();

 clsADC ADC;

 clsChan Chan0(&ADC);
 clsChan Chan1(&ADC);

#if  __INT_EMU !=1
 clsTst Tst  (100);
				Tst.No = 2;
 clsTst Tst1 (150);
#else
 clsTst Tst  (10);
 clsTst Tst1 (15);
#endif
				Tst.No  = 0;
				Tst1.No = 1;

 Tst.A = Tst1.A = &ADC;

 clsTmr  Tm (12,FALSE);

 word F_Id;

 if (Tm.IsEnabled())
		{
		 PutMsg ("Š ª¨¬-â® ®¡à §®¬ ®¡à-ç¨ª ã¦¥  ªâ¨¢¨§¨à®¢ «áï.\n");
		 Tm.Disable();
		}

 ADC.Enable(0);
 ADC.Enable(1);

 F_Id = Tm.CheckIn (ManyTimes ,Tst);
 F_Id = Tm.CheckIn (ManyTimes ,Tst1);

#if __INT_EMU !=1
 EnableInt  (TMR_IRQ);
#endif
		if (NOT Tm.IsEnabled())
				 FatalError ("“¦¥ ªâ®-â® ¨á¯®àâ¨« ®¡à ¡®âç¨ª.");

 Boolean			Cont = TRUE;

	while ( Cont )
	{
		if ( kbhit () )
		{
			switch ( getch () )
			{
				case	ESC:		Cont = FALSE;			break;
			}
		}
		else
		{
			Tm.Imit ();
			if (NOT Tm.IsEnabled())
				 FatalError ("“¦¥ ªâ®-â® ¨á¯®àâ¨« ®¡à ¡®âç¨ª.");

#if __INT_EMU !=1
	cPutMsg (2,19,"IntMask     => %x ",IntMask);
	cPutMsg (2,20,"IRQ state   => %02X",inp (0x21));
#endif

			cPutMsg (2,21,"Sys Timer   => %f ",SysTmr.ReadTime());
			cPutMsg (2,24,"Counter 1   => %f ",Tst.Count/100.0);
			cPutMsg (42,24,"Counter 2  => %f ",Tst1.Count/100.0);
			cPutMsg (2,23,"TimeQnt     => %f",Tm.GetTimeQnt()/1000.0);
			cPutMsg (2,22,"ADC Calling => %d",ADC.ADC_Call);

			for (int j = 0 ; j < 8 ; j++)
			 cPutMsg (6*j+1,15,"%05d",ADC.Values[j]);

		}
	}

#if  __INT_EMU!=1
 LS_Stop();
#endif

 SysTmr.Stop();
}

