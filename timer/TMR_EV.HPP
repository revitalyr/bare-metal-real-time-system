//		TMR_EV.hpp		(c) T & R, N (WA) ■ Донецк, 19940

#ifndef		__TMR_EV
	#define		__TMR_EV

	#ifndef		__DEFS
		#include		"DEFS.hpp"
	#endif		__DEFS

	// ═════ clsTmrEvent
	//
	//	Абстрактный класс реакции на таймерное событие. Предполагает
	//	порождение из себя и перекрытие метода void Action(void), к-рый
	//	выполняет какое-то действие по истечении интервала времени Interval
	//
	class		clsTmrEvent
	{
//	 friend class clsTimeServ;	// Для возможности доступа к
															// private данным класса
		//─────────────────────────  Типы    ───────────────────────────
		public:
			enum	eFunType					//  тип пользовательской ф-ции
			{
				Once,							//  одноразовая ф-ция
				ManyTimes,				//  ф-ция неоднократного использования
				None							//  неизвестная ф-ция
			};

		//─────────────────────────  Данные  ───────────────────────────
		private:
			eFunType   FunType ;   // тип ф-ции по кол-ву использования
			word       Id      ;   // идентификатор ф-ции
			word       Interval;   // Интервал времени, через к-рый осущ.
														// запуск ф-ции по ук.  UserFun
			int        Current ;   // Значение счетчика на тек. момент времени
			Boolean    Busy    ;   // Флаг того, что эта ф-ция уже работает

		protected:
		//─────────────────────────  Методы  ───────────────────────────
		private:
						void  SetFunType (eFunType Ft);
		protected:
		public:
						 clsTmrEvent     (uint TimeSlice);
						~clsTmrEvent     ();

		virtual void  Action       ()  ABSTRACT;
						word  GetId        ()  const;
	};

	#ifndef		__DEBUG
		#include		"TMR_EV.inl"
	#endif

#endif		__TMR_EV