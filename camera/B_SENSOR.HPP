//		B_SENSOR.hpp		(c) T & R (WA) þ ฎญฅๆช, 19970

#ifndef		__B_SENSOR
	#define		__B_SENSOR

	#ifndef		__INTERACT
		#include		"INTERACT.hpp"
	#endif		//__INTERACT

	DEFCLASS	clsBackSensor
						: public clsInteract
	{
		//อออออออออออออออออออออออออ  ’จฏ๋    อออออออออออออออออออออออออออ
		public:
		//อออออออออออออออออออออออออ   ญญ๋ฅ  อออออออออออออออออออออออออออ
		private:
		protected:
		//อออออออออออออออออออออออออ  ฅโฎค๋  อออออออออออออออออออออออออออ
		private:
		protected:
			static clsEvent	*	hSystem					(clsInteract *This, clsEvent *Event);
		public:
												clsBackSensor		();
												clsBackSensor		(clsBackSensor const &ToCpy);
												~clsBackSensor	();

			clsBackSensor		&	operator =			(clsBackSensor const &ToCpy);
			virtual						NotyfiChange
			DCL_NAME_OF;									//	ฌ๏ ชซ แแ 
	};

	#ifndef		__DEBUG
		#include		"B_SENSOR.inl"
	#endif

#endif		//__B_SENSOR