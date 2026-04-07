//		CAM_PAN.inl		(c) T & R (WA) ş „®­¥æª, 19970

#ifndef		__CAM_PAN_INL
	#define		__CAM_PAN_INL

	#ifndef		__CAM_PAN
		#include		"CAM_PAN.hpp"
	#endif

	#ifdef		__DEBUG
		#define		__D_FILE
		LOCAL	char			ClassN [] = "clsCamPanel::";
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

	//ÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄ´  protected-¬¥â®¤ë  ÃÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄ¿

	//ÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄ´  private-¬¥â®¤ë  ÃÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄ¿

	#ifdef		__DEBUG
		#undef		inline
	#endif		//__DEBUG
#endif		//__CAM_PAN_INL