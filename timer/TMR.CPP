//		TMR.cpp		(c) T & R, N (WA) ■ Донецк, 19940

#include		"TMR.hpp"
#include		"TMR.inl"

//#include    "Tmr_SR.hpp"



//═════════════════════╡  public-методы  ╞════════════════════════════════

/*
clsTimeServ  ::
~clsTimeServ  ()
{
}

uint clsTimeServ ::
GetMinInterval   ()
{
 uint Min =  Fun[0]->Interval;
	for (int i = 1; i < Fun.GetDim() ; i++)
	{
		if (Min > Fun[i]->Interval)
			 Min = Fun[i]->Interval;
	}
	 return Min;
}

uint clsTimeServ ::
GetMinIntervalNo   ()
{
 uint Min =  Fun[0]->Interval;

	for (int i = 1,Len = Fun.GetDim(); i < Len; i++)
	{
		if (Min > Fun[i]->Interval)
			 Min = Fun[i]->Interval;
	}
	 return i-1;
}


uint clsTimeServ ::
GetCurrentMin   ()
{
 int Min = Fun[Nearest]->Current,
		 MinNo = Nearest;
	for (int i = 0, Len = Fun.GetDim(); i < Len; i++)
	if (i != Nearest)
	{
	 int Tmp = Fun[i]->Current;
		if (Tmp <= Min)
		 {
			 if ( (Tmp < Min) OR (Fun[i]->Interval  < Fun[Nearest]->Interval) )
			 {
				 Min = Tmp;
				 MinNo = i;
			 }
		 }
 }
 return MinNo;
}
*/

Boolean	clsTimeServ ::
CheckIn (clsTmrSR *SR, eType Type, tTime Time)
{
	Boolean			Ok = FALSE;

#ifdef		__DEBUG
		if ( SR == NULL )
			FatalError ("%sCheckIn (clsTmrSR *%p !!!, Type %u, Time %ld)",
									NameOf (), SR, Type, Time);
		if ( Type >= TS_UNKNOWN )
			FatalError ("%sCheckIn (clsTmrSR *%p, Type %u ???, Time %ld)",
									NameOf (), SR, Type, Time);
		if ( Time <= 0 )
			FatalError ("%sCheckIn (clsTmrSR *%p, Type %u, Time %ld ???)",
									NameOf (), SR, Type, Time);
#endif

		if ( Flags [STARTED] )			//	Работа "на лету" - требуется осторожность
		{
			WaitEscape ();						//	Ждем выхода из фона
			Disable ();								//	Запретить прерывания на время регистрации
		}

		//	Добавить обработчик
		Reacts.Add (sItem (SR, Type, Time));

		if ( Flags [STARTED] )			//	Работа "на лету" - возможна перепланировка
		{
			SetNearest ();						//	скорректировать ближайшего
			Enable ();								//	Можно продолжать
		}

		Ok = TRUE;										//	А что еще?

		return Ok;
}

//	Start ()
//		Запустить таймер и отслеживание функций
//		Возвращает
Boolean	clsTimeServ::
Start ()
{
}
														//	Остановить таймер
			Boolean							Stop ();
/*
void	clsTimeServ::
Imit ()
{
#if		__INT_EMU==1
	if ( IsEnabled () )					IntServer.Imit (GetIntNo ());
#endif		__INT_EMU
}
*/

//═════════════════════╡  protected-методы  ╞═════════════════════════════

//	CheckOut (uint ToDelNo)
//		Удаление обработчика
//
Boolean	clsTimeServ ::
CheckOut (uint ToDelNo)
{
	Boolean		Ok = ( ToDelNo < Reacts.GetDim () );

#ifdef		__DEBUG
	if ( NOT Ok )
		FatalError ("%sCheckOut (ToDelNo %d) - при количестве %d",
								NameOf (), ToDelNo, Reacts.GetDim ());
#endif

		if ( Ok )
		{
			if ( Flags [STARTED] )		//	Работа "на лету" - требуется осторожность
			{
				WaitEscape ();					//	Ждать выхода из фона
				Disable ();							//	Притормозим
			}

			Reacts.Delete (ToDelNo);	//	Грохнем

			if ( Flags [STARTED] )		//	Работа "на лету" - возможна перепланировка
			{
				//	Еще кто-нибудь остался?
				if ( Reacts.GetDim () > 0 )
					if ( ToDelNo == Nearest )	//	Да - проверить необходимось перепланировки
						SetNearest ();			//	нужна перепланировка
					else ;								//	перепланировка не нужна
				else										//	Больше некого запускать - прихлопнем
					Flags.ClrBit (ACTIVE);

				Enable ();							//	Поехали дальше
			}
		}

		return Ok;
}

//═════════════════════╡  private-методы  ╞═══════════════════════════════

eExitStyle	clsTimeServ::
Service ()
{
		//	В первую очередь заботимся о синхронизации
		if ( Flags [CALL_ORIG] )			IntServer.CallOrig (GetIntNo ());

		if ( Flags [STARTED] )									//	Есть смысл ковыряться?
		{
			Flags.SetBit (INSIDE);								//	Отметимся
			TimeCnt++;														//	Время должно тикать

			if ( Flags [ACTIVE] )									//	Есть кого проверять?
			{
				//	Требуется перепланировка (и мы не в ней)?
				if ( Flags [REQ_PLAN] AND NOT Flags [CAPTURE] )
				{
					Flags.SetBit (CAPTURE);						//	Отметим свое присутствие
					SetNearest ();										//	Перепланировать ближайшего
					Flags.ClrBit (CAPTURE);						//	Освободили this
				}

				//	Пришло время запуска?
				if ( Flags [STARTED] AND TimeCnt >= TimeNear )
				{
					sItem				&	Item = Reacts [Nearest];

					if ( NOT Item.Flags [BUSY] )			//	Можно запускать?
					{
						Item.Flags.SetBit (BUSY);				//	Отметить занятость элемента
						Flags.SetBit (REQ_PLAN);				//	и запросить следующего

						//	Обработать текущего
						if ( NOT Item.Action (TimeCnt) OR Item.Flags [ONCE] )
							CheckOut (Nearest);						//	Больше вызывать не нужно
						else
							Item.Flags.ClrBit (BUSY);			//	Освободить текущего
					}
				}
      }

			Flags.ClrBit (INSIDE);								//	Отметимся
		}

		return ES_Normal ;
}

void clsTimeServ ::
SetNearest ()
{
	uint					N = Reacts.GetDim ();

		if ( N > 0 )
		{
			tTime			Temp;

			Nearest = 0;											TimeNear = Reacts [Nearest].NextUse;

			for (uint i = 1; i < N; i++)
				if ( (Temp = Reacts [i].NextUse) < TimeNear )
				{
					TimeNear = Temp;							Nearest = i;
				}

			Flags.ClrBit (REQ_PLAN);
		}
		else
			if ( Flags [STARTED] )
				Flags.ClrBit (ACTIVE);

}

//	WaitEscape ()
//		Ожидание выхода из Service
//
void	clsTimeServ::
WaitEscape ()
{
		while ( Flags [INSIDE] )	;
}

//	FindSR (clsTmrSR const *SR)
//		Поиск обработчика в Reacts
//
int	clsTimeServ::
FindSR (clsTmrSR const *SR)
{
	uint			N = Reacts.GetDim ();

		for (uint i = 0; i < N; i++)
			if ( Reacts [i].Reactor == SR )
				break;

		return i < N ? i : ERR_IND;
}
