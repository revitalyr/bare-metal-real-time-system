//		TMR.hpp		(c) T & R, N (WA) ■ Донецк, 19940

#ifndef		__TMR
	#define		__TMR

	#ifndef		__ISR
		#include		"ISR.hpp"
	#endif		__ISR

/*
	#ifndef		__BIT_VECT
		#include		"BIT_VECT.hpp"
	#endif		__BIT_VECT
*/

	#ifndef		__V_AREA
		#include		"V_AREA.hpp"
	#endif		__V_AREA

/*
	#define     ABSENCE 0xffff
	#define     ERR_ID  0xffff
*/

	class		clsTmrSR;

	// ════════════════════ clsTimeServ
	//
	//
	//
	//
	//
	//
	class		clsTimeServ
					: protected clsISR
	{
		//─────────────────────────  Типы    ───────────────────────────
		public:
			typedef		long			tTime;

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
				ACTIVE,						//	Признак наличия активных обработчиков
				CALL_ORIG,				//	Вызывать оригинальный обработчик
				CAPTURE,					//	Флаг занятости this
				REQ_PLAN,					//	Требуется перепланировка ближайшего
				INSIDE,						//	Находится в Service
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
				tTime					NextUse;	//	Время следующего запуска

											sItem ();
											sItem (clsTmrSR *Reactor, eType Type, tTime Interval);

				Boolean				Action (tTime CurTime);
        void					Set (tTime CurTime);
			};

		//─────────────────────────  Данные  ───────────────────────────
		private:
//			clsBitVect					ToStart;		// Признаки готовности к запуску
			clsBitSet						Flags;			// Флаги eFlags
			ulong								TimeCnt;		// Тек. время в тиках
			ulong								TimeNear;		// Время ближ. запуска
			word								Nearest;		// номер ближайшей ф-ции для запуска
			clsVectPA	<sItem>		Reacts;			// реакторы

		protected:
		//─────────────────────────  Методы  ───────────────────────────
		private:
			eExitStyle  				Service ();			// Перекрытие метода из clsISR

			void								SetNearest ();	// Установить ближ. к запуску
			void								WaitEscape ();	//	Ожидание выхода из Service
      																		//	Поиск обработчика в Reacts
			int									FindSR (clsTmrSR const *SR);
/*
			void								Enable ();	//	Запретить обработку
			void								Disable ();	//	Разрешить обработку

			uint				GetMinInterval  ();      // Получить min интервал
																				 // запуска ф-ций
			uint				GetMinIntervalNo();      // Получить No min интервал
																				 // запуска ф-ций
			uint				GetCurrentMin  ();      // Получить ближ.
																				 // готовую к запуску ф-цию
			eExitStyle	Run            ();
*/

		protected:
//					 void        SetCapture     (Boolean Cond);
														//	Для порожденных классов, работающих с
														//	аппаратурой
			virtual	Boolean			RealStart () ABSTRACT;
			virtual	Boolean			RealStop () ABSTRACT;
			virtual	void				ClearInterrupt () ABSTRACT;

														// Прекратить использование ф-ции
			void     						CheckOut (uint ToDelNo);

		public:
													clsTimeServ (uint IntNo, Boolean CallOrig,
																			 uint StackSize = 1024);

														//	Регистрация польз. ф-ции
			Boolean							CheckIn (clsTmrSR *SR, eType Type, tTime Time);
														//	Удаление обработчика
			Boolean							CheckOut (clsTmrSR const *SR);
														//	Запустить таймер и отслеживание функций
			Boolean							Start ();
														//	Остановить таймер
			Boolean							Stop ();
/*
						~clsTimeServ  ();

						void     Imit        ();

						Boolean  IsStarted   ();              // Признак запущенности наблюдений

						ulong   GetTimeCnt   () const;
*/
};


	#ifndef		__DEBUG
		#include		"TMR.inl"
	#endif

#endif		__TMR