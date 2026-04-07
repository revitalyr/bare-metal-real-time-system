//		TMR_SR.inl		(c) T & R, N (WA) ş „®­¥æª, 19940

#ifndef		__TMR_SR_INL
	#define		__TMR_SR_INL

	#ifndef		__TMR_SR
		#include		"TMR_SR.hpp"
	#endif

	#ifdef		__DEBUG
		#define		__D_FILE
		static		char		const		*	ClassN = "clsTmrSR::",
//														*	NotR = " - ­¥ à¥ «¨§®¢ ­®",
														*	PureV = " ¡áâà ªâ­ë© ¬¥â®¤";

		#ifndef		__LIBS
			#include		"Libs.hpp"
		#endif

		#define		inline
	#endif

	//ÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄ´  public-¬¥â®¤ë  ÃÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄ¿

/*
	inline	clsTmrSR::
	~clsTmrSR ()
	{
	}
*/

	//ÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄ´  protected-¬¥â®¤ë  ÃÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄ¿

	inline	clsTmrSR::
	clsTmrSR ()
	{
	}

	//ÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄ´  private-¬¥â®¤ë  ÃÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄ¿

	#ifdef		__DEBUG
		#undef		inline
	#endif		__DEBUG
#endif		__TMR_SR_INL