//		GAUGE_2.inl		(c) T & R (WA) ş „®­¥æª, 19970

#ifndef		__GAUGE_2_INL
	#define		__GAUGE_2_INL

	#ifndef		__GAUGE_2
		#include		"GAUGE_2.hpp"
	#endif

	#ifdef		__DEBUG
		#define		__D_FILE
		LOCAL	char			ClassN [] = "clsGauge2::";
/*
														NotR   [] = " - ­¥ à¥ «¨§®¢ ­®",
														PureV  [] = " ¡áâà ªâ­ë© ¬¥â®¤";
*/
		#ifndef		__LIBS
			#include		"Libs.hpp"
		#endif

		#define		inline
	#endif

	//ÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄ´  public-¬¥â®¤ë  ÃÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄ¿

	inline	clsGauge2::
	clsGauge2 ()
	{	}


	inline	clsGauge2::
	clsGauge2 (long MinV, long MaxV, uint LenV, uint _LenD)
						: clsVisiGauge (MinV, MaxV, LenV), LenD (_LenD), Val (0, LenD)
	{	}
	//ÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄ´  protected-¬¥â®¤ë  ÃÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄ¿

	//ÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄ´  private-¬¥â®¤ë  ÃÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄ¿

	#ifdef		__DEBUG
		#undef		inline
	#endif		//__DEBUG
#endif		//__GAUGE_2_INL