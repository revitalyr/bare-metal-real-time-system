//		TMR.inl		(c) T & R, N (WA) þ ฎญฅๆช, 19940

#ifndef		__TMR_INL
	#define		__TMR_INL

	#ifndef		__TMR
		#include		"TMR.hpp"
	#endif

	#ifndef		__TMR_SR
		#include		"TMR_SR.hpp"
	#endif		__TMR_SR

/*
	#ifndef		__DOS_H
		#include		<DOS.h>
	#endif		__DOS_H
*/

	#ifdef		__DEBUG
		#ifndef		__LIBS
			#include		"Libs.hpp"
		#endif

		#define		inline
	#endif

	//อออออออออออออออออออออต  public-ฌฅโฎค๋  ฦออออออออออออออออออออออออออออออออ
	//	clsTimeServ (uint IntNo, Boolean CallOrig, uint StackSize = 1024)
	//
	inline	clsTimeServ ::
	clsTimeServ (uint IntNo, Boolean CallOrig, uint StackSize)
							: clsISR (IntNo, TRUE, StackSize),
								TimeCnt  (0),
								TimeNear (0),
								Nearest  (ERR_IND),
								Reacts	 (0)
	{
		Flags.SetBit (CALL_ORIG, CallOrig);
	}

	//	CheckOut (clsTmrSR const *SR)
	//		“ค ซฅญจฅ ฎกเ กฎโ็จช  ฏฎ ง ค ญญฎฌใ ใช ง โฅซ๎
	//
	Boolean	clsTimeServ ::
	CheckOut (clsTmrSR const *SR)
	{
		int				No = FindSR (SR);
		Boolean		Ok = ( No != ERR_IND );

	#ifdef		__DEBUG
		if ( NOT Ok )
			FatalError ("%sCheckOut (clsTmrSR *%p) - ใค ซฅญจฅ ญฅง เฅฃจแโเจเฎข ญญฎฉ",
									NameOf (), SR);
	#endif

		return Ok AND CheckOut (No);
	}

/*
	inline Boolean
	clsTimeServ :: IsStarted ()
	{
	 return Started;
	}

	inline	void	clsTimeServ::
	SetCapture (Boolean Cond)
	{
		disable ();					Capture = Cond;					enable ();
	}

	inline ulong
	clsTimeServ :: GetTimeCnt () const
	{
	 return TimeCnt;
	}
*/
	//อออออออออออออออออออออต  protected-ฌฅโฎค๋  ฦอออออออออออออออออออออออออออออ

	//อออออออออออออออออออออต  private-ฌฅโฎค๋  ฦอออออออออออออออออออออออออออออออ

	inline	clsTimeServ::sItem::
	sItem ()
				: Reactor (NULL)
	{
		Interval = NextUse = 0;					Flags.SetBit (TS_UNKNOWN);
	}

	inline	clsTimeServ::sItem::
	sItem (clsTmrSR *_Reactor, eType Type, tTime _Interval)
				: Reactor (_Reactor), Interval (_Interval), NextUse (0)
	{
		Flags.SetBit (Type);
	}

	inline	Boolean	clsTimeServ::sItem::
	Action (tTime CurTime)
	{
#ifdef		__DEBUG
		if ( NOT Reactor )
			FatalError ("clsTimeServ::sItem::Action (CurTime %ld) - ญฅ ใแโ ญฎขซฅญ "
									"ฎกเ กฎโ็จช", CurTime);
#endif

		NextUse += Interval;
		return Reactor->Action (CurTime);
	}

	inline	void	clsTimeServ::sItem::
	Set (tTime CurTime)
	{
		NextUse = CurTime + Interval;
	}

	#ifdef		__DEBUG
		//ฤฤฤฤฤฤฤฤฤฤฤฤฤฤฤฤฤฤ  pure virtual function  ฤฤฤฤฤฤฤฤฤฤฤฤฤฤฤฤฤฤฤ
		#pragma		warn		-rvl


		#pragma		warn		+rvl

		#undef		inline
	#endif		__DEBUG
#endif		__TMR_INL