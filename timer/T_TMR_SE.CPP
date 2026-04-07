//		T_Tmr_Serv.cpp		(c) T & R (WA) ■ Донецк, 19940
//
//		Тестирование класса clsTmrServ
//

#define		__TIMED
#include		"Main.hpp"

#include		"Tmr_Serv.hpp"


#include		<dos.h>
#include		<conio.h>

class		clsKbd
				: public	clsISR
{
		char const		*	NameOf () const
											{	return "clsKbd::";				}

	public:
										clsKbd ();
		eExitStyle			Service ();
};

clsKbd::
clsKbd ()
			 : clsISR (9, TRUE, 500, 2)
{
}


eExitStyle	clsKbd::
Service ()
{
	byte			Val = inport (0x60);

		IntServer.CallOrig (GetIntNo ());

		if ( IntServer.IsIntEnable () )		IntServer.HardEnable (TRUE);

		uint		x = wherex (),
						y = wherey ();

		gotoxy (10, 19);				cprintf ("%02X", Val);			gotoxy (x, y);

		return ES_Normal;
}

//------------------------------------------------------------------------
/*
#include			<time.h>

class		clsTmr
				: public	clsISR
{
		char const		*	NameOf () const
											{	return "clsTmr::";				}

	public:
										clsTmr ();
		eExitStyle			Service ();
};

clsTmr::
clsTmr ()
			 : clsISR (8, TRUE, 500, 1)
{
}


eExitStyle	clsTmr::
Service ()
{
//		IntServer.CallOrig (GetIntNo ());

		if ( IntServer.IsIntEnable () )		IntServer.HardEnable (TRUE);

		uint		x = wherex (),
						y = wherey ();
		time_t	t = time(NULL);

		gotoxy (20, 19);
		cprintf("The number of seconds since January 1, 1970 is %ld",t);
		gotoxy (x, y);

		IntServer.HardEnable (FALSE);
		return ES_Chain;
}
*/
//------------------------------------------------------------------------
#define			MAX_CNT				40

class		clsSysTmr
				: public clsTimeServ
{
	private:
		Boolean			RealStart ();
		Boolean			RealStop ();
		void				ClearInterrupt ();

	public:
								clsSysTmr ();
								~clsSysTmr ();
		void				Imit ();
		Boolean			Togle ();
		uint				GetLevel () const;
};

clsSysTmr::
clsSysTmr ()
					: clsTimeServ (8, TRUE, 6/*MAX_CNT*/, 1024)
{
}

clsSysTmr::
~clsSysTmr ()
{
	Stop ();
}

void	clsSysTmr::
Imit ()
{
#if		__INT_EMU==1
		if ( IsEnabled () )					IntServer.Imit (GetIntNo ());
#endif
}

Boolean	clsSysTmr::
Togle ()
{
		return IsStarted () ? Stop () : Start ();
}

Boolean	clsSysTmr::
RealStart ()
{
	return	TRUE;
}

Boolean	clsSysTmr::
RealStop ()
{
	return	TRUE;
}

void	clsSysTmr::
ClearInterrupt ()
{
}

uint	clsSysTmr::
GetLevel () const
{
	return	IntServer.GetLevel (GetIntNo ());
}


clsSysTmr						*pSysTmr;

//------------------------------------------------------------------------
#include		<time.h>
#include		<math.h>
#include		"Tmr_SR.hpp"
#include		"Timer.hpp"

clsTimer		Time;

class		clsCounter
				: public clsTmrSR
{
		static	uint				CntItems;
		D_CHECK;
		uint								x, y;
		uint								Cnt;
		uint								No;
//		clsTimeServ::tTime	LastTime;
		double							LastTime;
//		long								Sum, Sum2;
		double							Sum, Sum2;

	private:
		Boolean   		Action (clsTimeServ::tTime CurTime);

	public:
									clsCounter ();

		void					Print ();

		virtual char const	*	NameOf () const
														{	return	"clsCounter::";						}
};

uint				clsCounter::CntItems = 0;

#define			COL_WIDTH		26
#define			NUM_COL			(80 / COL_WIDTH)

clsCounter::
clsCounter ()
{
		x = (CntItems % NUM_COL) * COL_WIDTH + 1;
		y = CntItems / NUM_COL + 2;
		LastTime = 0;					Cnt = 0;					Sum = Sum2 = 0;
		No = ++CntItems;
		I_CHECK (CntItems);
}

void	clsCounter::
Print ()
{
	double					Int, Disp;

		if ( Cnt > 2 )
		{
			double			N1 = 1. / ((Cnt - 1) * CLK_TCK);

			Int = Sum * N1;
			Disp = (Sum2 - Sum * Sum * N1) / ((Cnt - 1) - 1);
		}
		else
			Int = Disp = 0;

		::cPutMsg (x, y, "%2d:%7.4f %7.4f %5u", No, Int, sqrt (Disp), Cnt);
}


Boolean	clsCounter::
Action (clsTimeServ::tTime CurTime)
{
/*
		if ( NOT Check () )
			FatalError ("Action (CurTime %ld) - this = %p ???", CurTime, this);
*/
	double		cTime = Time.ReadTime ();

		if ( Cnt++ )
		{
//			word		Int = word (CurTime - LastTime);
			double		Int = cTime - LastTime;

			Sum += Int;				Sum2 += Int * Int;
		}

//		LastTime = CurTime;
		LastTime = cTime;


		long			k, j, m;
		Boolean		En = IntServer.IsIntEnable (),
							Fl = En;

		for (long i = 0; i < (MAX_CNT - No) * 200L; i++)
		{
			k = i;						j = k;				m = k + j;				k = m;
			if ( En )					IntServer.Enable (Fl = NOT Fl);
		}

//		pSysTmr->Imit ();
		IntServer.Enable (En);

		return TRUE;
}

//------------------------------------------------------------------------
#include		<conio.h>
#include		"Timer.hpp"

#define			MIN_INT				1

int
main (/*uint QntArgs, char const *Args []*/)
{
	uint										RetCode = 0;
	Boolean									Cont = TRUE;
	clsSysTmr								SysTmr;
	clsCounter							Cnts [MAX_CNT];
	uint										QntCnt = 0;
	uint										Int = 0;
	long										Cnt = 0;
	clsKbd									Kbd;
//	clsTmr									Tmr;
//	clsTimer								CurTime;

		clrscr ();						pSysTmr = &SysTmr;

//		_setcursortype (_NOCURSOR);

	cPutMsg (1, 1, "No %7.7s %7.7s %5.5s", "Int", "Sigm", "Cnt");
	cPutMsg (1, 23, "%7.7s   %3.3s    %5.5s    %2.2s",
									"Cnt", "Qnt", "State", "Mask");
#ifdef		__DEBUG
	PutMsg ("  	%4.4s, %4.4s", "Nested", "Level");
#endif
	cPutMsg (1, 25, "<Пробел> - вкл/выкл, <+> - добавить, <-> - удалить");

		while ( Cont )
		{
			if ( kbhit () )
				switch ( getch () )
				{
					case	' ':
						if ( NOT SysTmr.Togle () )
							FatalError ("Не удалось переключить");
						break;

					case	'+':
						if ( QntCnt < MAX_CNT )
						{
							if ( SysTmr.CheckIn (&Cnts [QntCnt++], Int += MIN_INT) == NO_TMR_HANDL )
								FatalError ("Не удалось зарегистрировать %d-го", QntCnt);
						}
						else
							Waiting ("Исчерпаны доступные счетчики");

						break;

					case	'-':
						if ( QntCnt > 0 )
						{
							if ( NOT SysTmr.CheckOut (&Cnts [--QntCnt]) )
								FatalError ("Не удалось удалить %d-го", QntCnt);

							Int -= MIN_INT;
						}
						else
							Waiting ("Нечего удалять");

						break;

					case	27:
						Cont = FALSE;										break;
				}

			for (uint i = 0; i < QntCnt; i++)
				Cnts [i].Print ();

			SysTmr.Imit ();
			::cPutMsg (1, 24, "%7ld   %3d    %-5.5s    %02Xh",
								Cnt++, QntCnt, SysTmr.IsStarted () ? "ВКЛ" : "ВЫКЛ", inportb (0x21));
#ifdef		__DEBUG
			::PutMsg ("  	%4d, %4d", SysTmr.GetMaxNested (), SysTmr.GetLevel ());

//			if ( Cont AND Cnt > 2000 )			Cont = FALSE;
#endif

		}

		_setcursortype (_NORMALCURSOR);

	return RetCode;
}