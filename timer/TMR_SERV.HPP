//		TMR_SERV.hpp		(c) T & R, N (WA) ■ Донецк, 19940

#ifndef		__TMR_SERV
	#define		__TMR_SERV

	#ifndef		__ISR
		#include		"ISR.hpp"
	#endif		__ISR

	#ifndef		__V_AREA
		#include		"V_AREA.hpp"
	#endif		__V_AREA

	#ifndef		__V_INT
		#include		"V_INT.hpp"
	#endif		__V_INT

	#define		NO_TMR_HANDL		clsTimeServ::tIdHandl (ERR_IND)

	class		clsTmrSR;

	class		clsTimeServ
					: protected clsISR
	{
		//═════════════════════════  Типы    ═══════════════════════════
		public:
			typedef		ulong			tTime;
			typedef		uint			tIdHandl;

			enum	eType					//  тип пользовательской ф-ции
			{
				ONCE,							//  одноразовая ф-ция
				PERIODICAL,				//  ф-ция неоднократного использования
				TS_UNKNOWN				//  неизвестная ф-ция
			};

		private:
			enum	eFlags
			{
				STARTED,					//	Признак успешной отработки Start
				ACTIVE,						//	Идет подсчет времени
				CALL_ORIG,				//	Вызывать оригинальный обработчик
				CAPTURE,					//	Флаг занятости this
				REQ_PLAN,					//	Требуется перепланировка ближайшего
				UNLOCK_INT,				//	В UnLock нужно разрешить прерывания
				EXTEND_PROC       //  Расширенная обработка - пост вызов нового пре-
													//  рывания типа 8-1C
			};

			enum	eItemFlags
			{
				BUSY = TS_UNKNOWN + 1,	// Флаг того, что эта ф-ция уже работает
			};

			struct	sItem							//	Элемент таблицы обработчиков
			{
				clsTmrSR		*	Reactor;	//	Обработчик
				clsBitSet			Flags;		//	тип функции и рабочие флаги
				tTime					Interval;	//	Интервал для периодических обработчиков

											sItem ();
											sItem (clsTmrSR *Reactor, eType Type, tTime Interval);

				sItem				&	operator = (sItem const &ToCpy);
				Boolean				Action (tTime CurTime);
			};

		//═════════════════════════  Данные  ═══════════════════════════
		private:
//			volatile
//			clsBitSet							Flags;				// Флаги eFlags
			ulong									TimeCnt;			// Тек. время в тиках
			ulong									TimeNear;			// Время ближ. запуска
			uint									Nearest;			// номер ближайшей ф-ции для запуска
			uint									Nested;				//	Уровень вложенности циклов
			clsVectPA	<sItem>			Reacts;				// реакторы                    ──┐
			clsVectT <tTime>			NextUse;			// Времена следующего запуска ──┘
			clsVectInt            IdVect;       // Вектор связей Id, зарегистрированных
																					// обработчиков

			uint                  ExtIntNo;     // Номер прерывания для пост-генерации

#ifdef		__DEBUG
			uint									MaxNested;
#endif

		protected:
		//═════════════════════════  Методы  ═══════════════════════════
		private:
														// virtual от clsISR (Regs - для флага IF)
//			eExitStyle  				Service (sAllReg *Regs);
			eExitStyle  				Service ();			// Перекрытие метода из clsISR

														//	Установить первого, ближайшего к запуску
			void								SetNearest ();
														//	Активизировать No-й обработчик
			void								Activate (uint No);
														//	Активизировать,начиная с No всех, кому
														//	приспело к моменту CurTime
			void								CycleActivate (uint No, ulong CurTime);
														//	Блокировка (CAPTURE) с запретом прерываний
			void                Lock ();
														//	Снятие последствий Lock ()
			void                UnLock ();

		protected:
														//	Конструктор для абстрактного класса
													clsTimeServ (uint IntNo, Boolean CallOrig,
																			 uint MaxHandles,
																			 uint StackSize = 1024);

														//	Для порожденных классов, работающих с
														//	аппаратурой
			virtual	Boolean			RealStart () ABSTRACT;
			virtual	Boolean			RealStop () ABSTRACT;
			virtual	void				ClearInterrupt () ABSTRACT;

		#ifdef		__DEBUG
			virtual char const	*	NameOf () const;
		#endif
		public:
													~clsTimeServ ();

														//	Регистрация пользовательской функции
														//	Возвращает внутренний Id или NO_TMR_HANDL
			tIdHandl						CheckIn (clsTmrSR *SR, tTime Time,
																	 eType Type = PERIODICAL);
														//	Удаление обработчика
			Boolean							CheckOut (clsTmrSR const *SR);
			Boolean							CheckOut (tIdHandl IdToDel);

														// Перепланировать обработчик Id,
														// точнее подкрутить NextUse и взвести флаг
														// перепланировки
			Boolean             RePlan   (tIdHandl Id, tTime Time);
														//	Запустить таймер и отслеживание функций
			Boolean							Start ();
														//	Остановить таймер
			Boolean							Stop ();
														//	TRUE - если удачно прошло Start
			Boolean							IsStarted () const;

			void                SetExtIntNo (uint IntNo);

														//	Определение Id обработчика
			tIdHandl						FindSR (clsTmrSR const *SR) const;
			clsTmrSR					*	GetSR (tIdHandl Id) const;
			ulong								GetCurTicks () const;

#ifdef		__DEBUG
			uint								GetMaxNested () const;
#endif
	};

	#ifndef		__DEBUG
		#include		"TMR_SERV.inl"
	#endif

#endif		__TMR_SERV