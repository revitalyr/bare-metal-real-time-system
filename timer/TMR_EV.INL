//		TMR_EV.inl		(c) T & R, N (WA) þ ฎญฅๆช, 19940

#ifndef		__TMR_EV_INL
	#define		__TMR_EV_INL

	#ifndef		__TMR_EV
		#include		"TMR_EV.hpp"
	#endif

	#ifdef		__DEBUG
		#ifndef		__LIBS
			#include		"Libs.hpp"
		#endif

		#define		inline
	#endif

	//อออออออออออออออออออออต  public-ฌฅโฎค๋  ฦออออออออออออออออออออออออออออออออ
	inline clsTmrEvent::
	clsTmrEvent (uint TimeSlice)
		: Interval (TimeSlice),
			Current  (TimeSlice)
	{
	 FunType =  None;
	 Busy    =  FALSE;
	 Id = 0;
	}

	inline clsTmrEvent::
	~clsTmrEvent ()
	{
	}

	inline void clsTmrEvent::
	SetFunType (eFunType Ft)
	{
	 FunType = Ft;
	}

	inline word clsTmrEvent::
	GetId () const
	{
	 return Id;
	}



	//อออออออออออออออออออออต  protected-ฌฅโฎค๋  ฦอออออออออออออออออออออออออออออ

	//อออออออออออออออออออออต  private-ฌฅโฎค๋  ฦอออออออออออออออออออออออออออออออ


	#ifdef		__DEBUG
		//ฤฤฤฤฤฤฤฤฤฤฤฤฤฤฤฤฤฤ  pure virtual function  ฤฤฤฤฤฤฤฤฤฤฤฤฤฤฤฤฤฤฤ
		#pragma		warn		-rvl

		#pragma		warn		+rvl

		#undef		inline
	#endif		__DEBUG
#endif		__TMR_EV_INL