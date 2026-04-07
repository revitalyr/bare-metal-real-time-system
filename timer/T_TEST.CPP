//		T_TEST.cpp		(c) T & R (WA) ■ Донецк, 19940
//
//
//
//#define		__TIMED
#include		"Main.hpp"
#include    "T_test.hpp"

static void
DummyFun ()
{
 int a,b;
 a = 0 ; b = 1;
 for (ulong i = 0L ; i < 4900L ;i++)
 {
	 a *= b*b;
	 b = a + 2*b;
	 b = a - (6*b);
	 a = b*a - 2*a*a;
 }
}

sTestTmr::
sTestTmr(clsTimeServ * S)
 : clsTmrSR(),
	Active   (FALSE),
	Time     (0),
	IdTmr    (NO_TMR_HANDL),
	Sheduler (S)
{
#ifdef		__DEBUG
 Entry = 0;
#endif
}

sTestTmr::
~sTestTmr()
{
 Stop();
}

Boolean sTestTmr::
IsActive() const
{
 return Active;
}

Boolean sTestTmr::
Start ()
{
	Boolean Ok = TRUE;
#ifdef		__DEBUG
		if (NOT Sheduler )
			FatalError ("sTestTmr::Start () А где-же таймер ???");

		if (NOT Time)
			FatalError ("sTestTmr::Start () не установлен интервал запуска");
#endif

	IdTmr = Sheduler->CheckIn (this,Time);

	if (IdTmr == NO_TMR_HANDL) Ok = FALSE;
		 else Active = TRUE;
	return Ok;
}

Boolean sTestTmr::
Stop ()
{
 Boolean Ok = TRUE;
 if (Active AND IdTmr != NO_TMR_HANDL)
	{
	 Ok = Sheduler->CheckOut (IdTmr);
	 IdTmr = NO_TMR_HANDL ; Active = FALSE;
	}
 return Ok;
}

Boolean sTestTmr::
Action (clsTimeServ::tTime /*CurTime*/)
{
#ifdef		__DEBUG
 Entry++;
#endif
 return Stop ();
}

#ifdef		__DEBUG
char const * sTestTmr::
Info   ()
{
 static char Buf [80];
 sprintf (Buf,"Обработчик % 03d. (%05d)",IdTmr,Entry);
 return Buf;
}
#endif

sTestUnit::
sTestUnit(clsTimeServ * S)
 : sTestTmr (S),
	 WorkSet  (0)
{
}

sTestUnit::
~sTestUnit ()
{
 for (int i = 0 ; i < WorkSet.GetDim(); i++)
	delete WorkSet[i];
}

uint  sTestUnit::
CreateNext (ulong TimeSlice)
{
#ifdef		__DEBUG
		if (NOT Sheduler  )
			FatalError ("sTestUnit::CreateNext где таймер ???");
#endif
 sTestTmr * Next = new sTestTmr (Sheduler);
						Next->Time = TimeSlice;
 return   WorkSet.Add (Next);
}

Boolean  sTestUnit::
Action (clsTimeServ::tTime /*CurTime*/)
{
#ifdef		__DEBUG
 Entry++;
#endif

 Boolean Ok = TRUE;
	for (uint i = 0 ; i < WorkSet.GetDim() AND Ok; i++)
	if (NOT WorkSet[i]->IsActive())
	{
	 Ok = WorkSet[i]->Start();

	 DummyFun();

	 Sheduler->RePlan (WorkSet[i]->IdTmr,WorkSet[i]->Time + 10);
	}
#ifdef		__DEBUG
		if ( NOT Ok )
			IntServer.FatalError ("Something wrong !!!!");
#endif

	return Ok;
}


sWatchDog::
sWatchDog (clsTimeServ * S)
 : sTestTmr (S),
	 UnderSV  (MAX_SV)
{
 UnderSV.ReSize   (0);
 UnderSV.SetBound (MAX_SV);
}

Boolean sWatchDog::
Action (clsTimeServ::tTime /*CurTime*/)
{
 Boolean Ok = TRUE;
#ifdef		__DEBUG
 Entry++;
#endif
 for (int i = 0 ; i < UnderSV.GetDim() ; i++)
	 Ok = Ok  AND UnderSV[i]->Stop();
 Stop();
	return Ok;
}

#ifdef		__DEBUG
char const *  sWatchDog::
Info ()
{
 static char Buf[80];
	sprintf (Buf,"%s (Сторож)",sTestTmr::Info());
 return Buf;
}
#endif

sSheduler::
sSheduler (uint IntNo, Boolean CallOrig,
					 uint MaxHandles)
	 :	clsTimeServ (IntNo,CallOrig,MaxHandles,1024)
{
}

#define MAX_HANDLES 35
#define INT_NO      8


int
main (/*uint QntArgs, char const *Args []*/)
{
#ifdef		__DEBUG
	Free (NULL);
#endif

 uint	RetCode = 0;
 int  TimeVect [4] = {40,70,65,100};
 int  TimeSlice = 30;
 int  DogTime   = 600;
	sSheduler Shed (INT_NO,TRUE,MAX_HANDLES);
	sTestUnit Unit (&Shed);
						Unit.Time  = TimeSlice;
	sWatchDog Guard(&Shed);
						Guard.Time = DogTime;

	for (int i = 0 ; i < sizeof (TimeVect)/sizeof(TimeVect[0]) ; i++)
		Unit.CreateNext ((ulong)TimeVect[i]);
	Guard.UnderSV = Unit.WorkSet;
	Guard.UnderSV.Add (&Unit);

	Unit.Start();  Guard.Start();	 Shed.Start ();

	Boolean Cont = TRUE;

	clrscr();

	if (Shed.IsStarted()) cPutMsg (1,1,"Поехали");

	while (Cont)
	{
#ifdef __DEBUG
	 for (i = 0 ; i < Unit.WorkSet.GetDim() ; i++)
		cPutMsg (1,5+i,"%s",Unit.WorkSet[i]->Info());
	 cPutMsg (1,5+i,"%s",Unit.Info());
	 cPutMsg (1,6+i,"%s",Guard.Info());
#endif
		if (kbhit()) Cont = FALSE;
	}
	Shed.Stop ();

#ifdef __DEBUG
	cPutMsg   (1,8+Unit.WorkSet.GetDim(),"Use Stack %d",
								 IntServer.UsedStackSize(INT_NO));
	Wait();
#endif

	return RetCode;
}


