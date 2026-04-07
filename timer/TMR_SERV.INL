//		TMR_SERV.inl		(c) T & R, N (WA) ■ Донецк, 19940

#ifndef		__TMR_SERV_INL
	#define		__TMR_SERV_INL

	#ifndef		__TMR_SERV
		#include		"TMR_SERV.hpp"
	#endif

	#ifndef		__TMR_SR
		#include		"TMR_SR.hpp"
	#endif		__TMR_SR

	#ifdef		__DEBUG
		#define		__D_FILE
		static		char		const		*	ClassN = "clsTimeServ::",
//														*	NotR = " - не реализовано",
														*	PureV = "абстрактный метод";
		#ifndef		__LIBS
			#include		"Libs.hpp"
		#endif

		#define		inline
	#endif

	//─────────────────────┤  public-методы  ├────────────────────────────────┐

	//	CheckOut (clsTmrSR const *SR)
	//		Удаление обработчика по заданному указателю
	//
	inline	Boolean	clsTimeServ ::
	CheckOut (clsTmrSR const *SR)
	{
		tIdHandl	No = FindSR (SR);
		Boolean		Ok = ( No != NO_TMR_HANDL );

	#ifdef		__DEBUG
		if ( NOT Ok )
			clsIntServ::FatalError ("%sCheckOut (clsTmrSR *%p) - удаление незарегистрированной",
									NameOf (), SR);
	#endif

		return Ok AND CheckOut (No);
	}

	//	TRUE - если удачно прошло Start
	inline	Boolean	clsTimeServ ::
	IsStarted () const
	{
		return GetUsrFlag (STARTED);
	}

	inline	clsTmrSR	*	clsTimeServ ::
	GetSR (tIdHandl Id) const
	{
#ifdef		__DEBUG
		if ( Id == NO_TMR_HANDL OR Id >= Reacts.GetDim () )
			FatalError ("%sGetSR (Id %d ???) - всего %d", NameOf (), Reacts.GetDim ());
#endif
		return Reacts [Id].Reactor;
	}

	inline	ulong	clsTimeServ ::
	GetCurTicks () const
	{
		return TimeCnt;
	}

	inline void clsTimeServ ::
	SetExtIntNo (uint IntNo)
	{
		SetUsrFlag (EXTEND_PROC, ( (ExtIntNo = IntNo) != uint (ERR_IND) ));
	}

	//─────────────────────┤  protected-методы  ├─────────────────────────────┐

	//─────────────────────┤  private-методы  ├───────────────────────────────┐
	inline	void	clsTimeServ::
	Lock ()
	{
		Boolean				IntState = IntServer.Enable (FALSE);

//		Flags.SetBit (UNLOCK_INT, IntServer.Enable (FALSE));
//		Flags.SetBit (CAPTURE);								IntServer.Enable (IntState);
		SetUsrFlag (CAPTURE);								IntServer.Enable (IntState);
	}

	inline	void	clsTimeServ::
	UnLock ()
	{
#ifdef		__DEBUG
//		if ( NOT Flags [CAPTURE] )
		if ( NOT GetUsrFlag (CAPTURE) )
			FatalError ("%sUnLock () why ???", NameOf ());
#endif
		Boolean				IntState = IntServer.Enable (FALSE);

//		Flags.ClrBit (CAPTURE);								IntServer.Enable (IntState);
		ClrUsrFlag (CAPTURE);								IntServer.Enable (IntState);
//		IntServer.Enable (Flags [UNLOCK_INT]);
	}

	inline	clsTimeServ::sItem::
	sItem ()
				: Reactor (NULL)
	{
		Interval = 0;										Flags.SetBit (TS_UNKNOWN);
	}

	inline	clsTimeServ::sItem::
	sItem (clsTmrSR *_Reactor, eType Type, tTime _Interval)
				: Reactor (_Reactor), Interval (_Interval)
	{
		Flags.SetBit (Type);
	}

	inline	clsTimeServ::sItem	&	clsTimeServ::sItem::
	operator = (sItem const &ToCpy)
	{
		Reactor = ToCpy.Reactor;				Interval = ToCpy.Interval;
		Flags = ToCpy.Flags;

		return *this;
	}

	#ifdef		__DEBUG
		#undef		inline
	#endif		__DEBUG
#endif		__TMR_SERV_INL