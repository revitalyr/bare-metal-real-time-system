//		Tmr_Serv.cpp		(c) T & R, N (WA) ■ Донецк, 1994-950

#include		"Tmr_Serv.hpp"
#include		"Tmr_Serv.inl"

ulong   InTimer = 0L;
ulong   InActivate = 0L;
uint    ReactsCnt = 0;
uint    R_No      = 0xFFFF;
uint    R_Busy    = 0xFFFF;

	inline	Boolean	clsTimeServ::sItem::
	Action (tTime CurTime)
	{
#ifdef		__DEBUG
		if ( NOT Reactor )
			IntServer.FatalError ("clsTimeServ::sItem::Action (CurTime %ld) - "
															"не установлен обработчик", CurTime);
#endif
		return Reactor->Action (CurTime);
	}

#include		<dos.h>
//─────────────────────┤  public-методы  ├────────────────────────────────┐

clsTimeServ::
~clsTimeServ ()
{
#ifdef		__DEBUG
		if ( IsStarted () )
			IntServer.FatalError ("%s~clsTimeServ () - Started ", NameOf ());
#endif
	NextUse.Reset();
	IdVect.Reset();
	while ( Reacts.GetDim() )
		Reacts.Delete (0);
}


//	CheckIn (clsTmrSR *SR, tTime Time, eType Type = PERIODICAL);
//		Регистрация обработчика
//
clsTimeServ ::tIdHandl	clsTimeServ ::
CheckIn (clsTmrSR *SR, tTime Time, eType Type)
{
	tIdHandl					Id = NO_TMR_HANDL;

#ifdef		__DEBUG
		if ( SR == NULL )
			IntServer.FatalError ("%s%sCheckIn (clsTmrSR *%p !!!, Type %u, Time %ld)",
									ClassN, NameOf (), SR, Type, Time);
		if ( Type >= TS_UNKNOWN )
			IntServer.FatalError ("%s%sCheckIn (clsTmrSR *%p, Type %u ???, Time %ld)",
									ClassN, NameOf (), SR, Type, Time);
		if ( Time <= 0 )
			IntServer.FatalError ("%s%sCheckIn (clsTmrSR *%p, Type %u, Time %ld ???)",
									ClassN, NameOf (), SR, Type, Time);
		if ( Reacts.GetDim () != IdVect.GetDim () OR
				 Reacts.GetDim () != NextUse.GetDim () OR
				 IdVect.GetDim () != NextUse.GetDim ()  )
			IntServer.FatalError ("%s%sCheckIn (clsTmrSR *%p, Type %u, Time %ld) "
									"нарушение размерностей: Reacts %d, NextUse %d, IdVect %d",
									ClassN, NameOf (), SR, Type, Time, Reacts.GetDim (),
									NextUse.GetDim (), IdVect.GetDim ());
#endif

		if ( IsStarted () )						Lock ();

		//	Добавить обработчик
		Id = Reacts.Add  (sItem (SR, Type, Time));
		NextUse.Add ((tTime const) (TimeCnt + Time));
		IdVect.Add  (Id);

#ifdef		__DEBUG
		if ( Id != NextUse.GetDim () - 1 )
			IntServer.FatalError ("%s%sCheckIn (clsTmrSR *%p, Type %u, Time %ld) "
														"Id = %d вместо %d",
									ClassN, NameOf (), SR, Type, Time, Id, NextUse.GetDim () - 1);
#endif


		if ( IsStarted () )					//	Работа "на лету" - возможна перепланировка
		{
			SetNearest ();						//	скорректировать ближайшего
			SetUsrFlag (ACTIVE);			//	Если начинали с нуля
			UnLock ();
		}

		return Id;
}

//	CheckOut (tIdHandl IdToDel)
//		Удаление обработчика
//
Boolean	clsTimeServ ::
CheckOut (tIdHandl IdToDel)
{
	Boolean		Ok = ( IdToDel < IdVect.GetDim () );

#ifdef		__DEBUG
		if ( NOT Ok )
			IntServer.FatalError ("%s%sCheckOut (IdToDel %d) - при количестве %d",
														ClassN, NameOf (), IdToDel, Reacts.GetDim ());
		if ( IdToDel == NO_TMR_HANDL )
			IntServer.FatalError ("%s%sCheckOut (IdToDel %d == NO_TMR_HANDL ???)",
														ClassN, NameOf (), IdToDel);
#endif

		if ( Ok )
		{
			uint			DelNo = IdVect [IdToDel];   // Удаляемый эл-т

#ifdef		__DEBUG
			if ( DelNo >= Reacts.GetDim () OR DelNo >= NextUse.GetDim () )
				IntServer.FatalError ("%s%sCheckOut (IdToDel %d ???)  Id = %d "
															"max (Reacts [%d], NextUse [%d])",
															ClassN, NameOf (), IdToDel, DelNo,
															Reacts.GetDim (), NextUse.GetDim ());
#endif

			if ( IsStarted () )				Lock ();

			for (uint i = 0; i < IdVect.GetDim (); i++)
			{
				uint		j = IdVect [i];

				if ( j != NO_TMR_HANDL AND j > DelNo )					IdVect [i]--;
			}

			Reacts.Delete ( DelNo );	       // Грохнем
			NextUse.Delete( DelNo );         //
			IdVect.Delete (IdToDel);
//			IdVect [IdToDel] = NO_TMR_HANDL; // Уже не используется

			if ( IsStarted () )				//	Работа "на лету" - возможна перепланировка
			{
				//	Еще кто-нибудь остался?
				if ( Reacts.GetDim () > 0 )
					if ( IdToDel == Nearest )	//	Да - проверить необходимось перепланировки
						SetNearest ();			//	нужна перепланировка
					else ;								//	перепланировка не нужна
				else										//	Больше некого запускать - прихлопнем
//					Flags.ClrBit (ACTIVE);
					ClrUsrFlag (ACTIVE);

			 UnLock ();
			}
		}//Ok

	return Ok;
}



// Перепланировать обработчик Id,
// точнее подкрутить NextUse и взвести флаг
// перепланировки
Boolean  clsTimeServ ::
RePlan   (tIdHandl Id, tTime Time)
{
	Boolean 		Ok = TRUE;

		if ( IsStarted () )
		{
			tIdHandl		No = IdVect [Id];

#ifdef		__DEBUG
		if ( NOT Time )
			IntServer.FatalError ("%s%s RePlan Time = %ld", ClassN, NameOf (),Time);

		if ( No == NO_TMR_HANDL )
			IntServer.FatalError ("%s%s RePlan На ... его (%d) перепланировать.",
														ClassN, NameOf (),Id);
#endif

			sItem & Item  = Reacts [No];

			Lock ();
//????????????????????????????????????????
			NextUse [No]  = Item.Interval = Time;  // Подменим на новый интервал
			SetNearest ();								         // Перепланировали
			UnLock ();
		}

		return Ok;
}

//	Start ()
//		Запустить сервер и отслеживание функций.
//		Запускать при отсутствии обработчиков разрешается.
//		Запуск уже запущенного сервера считается синхронизирующим -
//		счетчик времени сбрасывается в 0 и все обработчики перепланируются
//		с текущего момента.
//		Возвращает FASLE при неудаче инициализации аппаратуры.
//
Boolean	clsTimeServ::
Start ()
{
	Boolean			Ok	= IsStarted ();
	uint				N		= Reacts.GetDim ();

#ifdef		__DEBUG
		if ( NOT Ok AND GetUsrFlag (ACTIVE) )
			IntServer.FatalError ("%s%sStart () Not Started but ACTIVE", ClassN, NameOf ());
		if ( NOT Ok AND GetUsrFlag (CAPTURE) )
			IntServer.FatalError ("%s%sStart () Not Started but CAPTURE", ClassN, NameOf ());
#endif

		TimeCnt = 0;												//	Сброс текущего времени

		if ( N > 0 )												//	Есть зарегистрированные ?
		{
			Lock ();													//	На всякий случай блокируемся
			for (uint i = 0; i < N; i++)			//	Синхронизация всех
				NextUse [i] = Reacts [i].Interval;

			SetNearest ();										//	Планировка ближайшего
			SetUsrFlag (ACTIVE);							//	Начинаем считать время
			UnLock ();												//	Можно расслабиться
		}
		else
			ClrUsrFlag (ACTIVE);							//	Некого обрабатывать

		if ( (Ok = Ok OR RealStart ()) )		//	Инициализация аппаратуры
		{
			if ( NOT IsStarted () )						Enable ();
			SetUsrFlag (STARTED);							//	Откроемся
		}

		return Ok;
}

//	Stop ()
//		Остановить таймер
//
Boolean	clsTimeServ::
Stop ()
{
	Boolean			Ok = NOT IsStarted () OR RealStop ();

		if ( IsStarted () )
		{
//			WaitEscape ();								//	На всякий случай подждем
			while ( TRUE )
			{
				Lock ();
				if ( Nested == 0 )			break;
				UnLock ();
			}

			Disable ();										//	Закроемся
			TimeCnt = 0;									//	Сброс текущего времени
			ClrUsrFlag (ACTIVE);					//	Некого не обрабатывать
			ClrUsrFlag (STARTED);					//	И вообще...
			UnLock ();
		}

		return Ok;
}

//	FindSR (clsTmrSR const *SR)
//		Поиск обработчика в Reacts
//
clsTimeServ::tIdHandl	clsTimeServ::
FindSR (clsTmrSR const *SR) const
{
	uint			N = Reacts.GetDim ();

		for (uint i = 0; i < N; i++)
			if ( Reacts [i].Reactor == SR )
				break;

		return i < N ? i : NO_TMR_HANDL;
}

//─────────────────────┤  protected-методы  │─────────────────────────────┐

//	clsTimeServ (uint IntNo, Boolean CallOrig, uint MaxHandles,
//							 uint StackSize = 1024)
//
clsTimeServ ::
clsTimeServ (uint IntNo, Boolean CallOrig, uint MaxHandles, uint StackSize)
//						: clsISR (IntNo, FALSE, StackSize, MaxHandles, UR_OnlyRead),
						: clsISR (IntNo, FALSE, StackSize, MaxHandles),
							TimeCnt  (0),
							TimeNear (0),
							Nearest  (ERR_IND),
							Reacts	 (MaxHandles),
							NextUse  (MaxHandles),
							IdVect   (MaxHandles),
							Nested   (0)
{
		SetUsrFlag (CALL_ORIG, CallOrig);

		Reacts.SetBound  (MaxHandles);						Reacts.ReSize  (0);
		NextUse.SetBound (MaxHandles);						NextUse.ReSize (0);
		IdVect.SetBound  (MaxHandles);						IdVect.ReSize  (0);


#ifdef		__DEBUG
		MaxNested = 0;
#endif
}

//─────────────────────┤  private-методы  ├───────────────────────────────┐
eExitStyle	clsTimeServ::
//Service (sAllReg *Regs)
Service ()
{
		//	В первую очередь заботимся о синхронизации
//		IntServer.Enable (FALSE);
		if ( GetUsrFlag (CALL_ORIG) )			IntServer.CallOrig (GetIntNo ());
		else															ClearInterrupt ();

		if ( IsStarted () ) 										//	Есть смысл ковыряться?
		{
			TimeCnt++;														//	Время должно тикать

//--------------------
			InTimer = TimeCnt;
			ReactsCnt = Reacts.GetDim();
//--------------------

			if ( GetUsrFlag (ACTIVE) )									//	Есть кого проверять?
			{
				if ( NOT GetUsrFlag (CAPTURE) )					//	Если не заблокированы
				{
					if ( IntServer.IsIntEnable () )		IntServer.HardEnable (TRUE);

					//	Пришло время запуска? (STARTED - может измениться в фоне)
					if ( IsStarted () AND TimeCnt >= TimeNear )
					{
						if ( Nested++ == 0 )						//	Вложенные активизации запрещены
						{
							uint				i = Nearest;			//	Локальная - чтобы без коллизий
//							tTime				t = TimeNear;
//							uint				N = NextUse.GetDim ();

							Activate (i);									//	Активизировать текущего

/*
							if ( NOT GetUsrFlag (CAPTURE) )
								while ( ++i < N )							//	Посмотреть на конкурентов
								if ( NextUse [i] <= t ) Activate (i);
*/
							CycleActivate (Nearest, TimeNear);
						}

						Nested--;												//	Откручиваем вложенность
					}

					//	Требуется перепланировка (и мы не в ней)?
					if ( GetUsrFlag (REQ_PLAN) )
					{
						Lock ();												//	Блокируемся
						SetNearest ();									//	Перепланировать ближайшего
						UnLock ();											//	Освободили this
					}
				}

				IntServer.HardEnable (FALSE);

				//  Генерация хвостового прерывания
				if ( GetUsrFlag (EXTEND_PROC) AND NOT GetUsrFlag (CAPTURE) )
				{
					ClrUsrFlag (EXTEND_PROC);
					if ( IntServer.IsIntEnable () )		IntServer.HardEnable (TRUE);
#if __INT_EMU == 1
					IntServer.Imit  (ExtIntNo);
#else
					union REGS TmRegs;
					int86 (ExtIntNo,&TmRegs,&TmRegs);
#endif

					SetUsrFlag (EXTEND_PROC);
				}
			}

		}

		return ES_Normal;
}

void	clsTimeServ ::
CycleActivate (uint No, ulong CurTime)
{
		Activate (No);													//	Активизировать текущего

		if ( NOT GetUsrFlag (CAPTURE) )					//	NextUse никто не крутит?
		{																				//	Посмотреть на конкурентов
			uint					N = NextUse.GetDim ();	//	по кольцу
			uint					i = No + 1;							//	Требуется быстрый доступ
			tTime				*	Temp = &NextUse [i];		//	к элементам массива

			for ( ; i < N; i++)
				if ( *Temp++ <= CurTime )						//	Пришло время ?
					Activate (i);											//	всех после No

			for (Temp = &NextUse [(i = 0)]; i < No; i++)
				if ( NextUse [i] <= CurTime )				//	Пришло время ?
					Activate (i);											//	всех до No
		}
}

//	Activate (uint No)
//		Активизировать No-й обработчик
//
void clsTimeServ ::
Activate (uint No)
{
	sItem				&	Item = Reacts [No];

//-----------------------
					 R_No   = No;
					 R_Busy = Item.Flags [BUSY];
					 InActivate++;
//-----------------------

		if ( NOT Item.Flags [BUSY] )				//	Можно запускать?
		{
			Lock ();													//	Прикроемся
			Item.Flags.SetBit (BUSY);					//	Отметить занятость элемента
			SetUsrFlag (REQ_PLAN);						//	и запросить следующего
			NextUse [No] += Item.Interval;		//	Считаем, что выполнился
			UnLock ();												//	Откроемся

			if ( NOT Item.Action (TimeCnt) )	//	Обработать текущего
			{																	//	Он отказывается выполняться
				Lock ();												//	Прикроемся
				NextUse [No] -= Item.Interval;	//	Крутим обратно - еце не отработали
				Item.Flags.ClrBit (BUSY);				//	Освободить текущего
				UnLock ();											//	Откроемся
			}
			else															//	Обработался нормально
				if ( Item.Flags [ONCE] )				//	Одноразовый ?
					CheckOut (No);								//	Больше вызывать не нужно
				else
					Item.Flags.ClrBit (BUSY);			//	Освободить текущего

//-----------------------
					 InActivate--;
//-----------------------
		}
}

void clsTimeServ ::
SetNearest ()
{
	uint					N = NextUse.GetDim ();

		if ( N > 0 )
		{
			uint			i = 1;

			TimeNear = NextUse [(Nearest = 0)];

			if ( N > 1 )
				for (tTime *Temp = &NextUse [i]; i < N; i++)
					if ( NOT Reacts [i].Flags [BUSY] AND *Temp++ <= TimeNear )
						TimeNear = NextUse [(Nearest = i)];

			ClrUsrFlag (REQ_PLAN);
		}
		else
			if ( IsStarted () )
				ClrUsrFlag (ACTIVE);
}

/*
//	WaitEscape ()
//		Ожидание выхода из Service
//
void	clsTimeServ::
WaitEscape ()
{
	Boolean			StatInt = IntServer.Enable (FALSE);
	Boolean			Busy = Flags [INSIDE];

#if		__INT_EMU == 0
		while ( Busy )
		{
			IntServer.Enable (TRUE);
			IntServer.Enable (FALSE);
			Busy = Flags [INSIDE];
		}
		Flags.ClrBit (ACTIVE);
#endif
		IntServer.Enable (StatInt);
}
*/

#ifdef		__DEBUG
	char const *	clsTimeServ::
	NameOf () const
	{
		return ClassN;
	}

	uint	clsTimeServ::
	GetMaxNested () const
	{
		return MaxNested;
	}

	//──────────────────  pure virtual function  ───────────────────
	#pragma		warn		-rvl

		Boolean	clsTimeServ::
		RealStart ()
		{
			IntServer.FatalError ("%s%sRealStart () %s", ClassN, NameOf (), PureV);
		}

		Boolean	clsTimeServ::
		RealStop ()
		{
			IntServer.FatalError ("%s%sRealStop () %s", ClassN, NameOf (), PureV);
		}

		void	clsTimeServ::
		ClearInterrupt ()
		{
			IntServer.FatalError ("%s%sClearInterrupt () %s", ClassN, NameOf (), PureV);
		}
	#pragma		warn		+rvl
#endif		__DEBUG
