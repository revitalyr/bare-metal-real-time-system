//		B_SENSOR.inl		(c) T & R (WA) ş „®­¥æª, 19970

#ifndef		__B_SENSOR_INL
	#define		__B_SENSOR_INL

	#ifndef		__B_SENSOR
		#include		"B_SENSOR.hpp"
	#endif

	#ifdef		__DEBUG
		#define		__D_FILE
		LOCAL	char			ClassN [] = "clsBackSensor::";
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

	inline	clsBackSensor::
	clsBackSensor ()
								: clsInteract (hSystem)
	{
	}


	//ÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄ´  protected-¬¥â®¤ë  ÃÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄ¿

	//ÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄ´  private-¬¥â®¤ë  ÃÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄ¿

	#ifdef		__DEBUG
		#undef		inline
	#endif		//__DEBUG
#endif		//__B_SENSOR_INL