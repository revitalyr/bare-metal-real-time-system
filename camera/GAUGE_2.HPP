//		GAUGE_2.hpp		(c) T & R (WA) þ ฎญฅๆช, 19970

#ifndef		__GAUGE_2
	#define		__GAUGE_2

	#ifndef		__V_GAUGE
		#include		"V_GAUGE.hpp"
	#endif		//__V_GAUGE

	#ifndef		__VIS_FLT
		#include		"VIS_FLT.hpp"
	#endif		//__VIS_FLT

	DEFCLASS	clsGauge2
						: public clsVisiGauge
	{
		//อออออออออออออออออออออออออ  ’จฏ๋    อออออออออออออออออออออออออออ
		public:
		//อออออออออออออออออออออออออ   ญญ๋ฅ  อออออออออออออออออออออออออออ
		private:
			uint						LenD;
			clsVisiFlt			Val;
		protected:
		//อออออออออออออออออออออออออ  ฅโฎค๋  อออออออออออออออออออออออออออ
		private:
		protected:
		public:
											clsGauge2			();
											clsGauge2			(long MinV, long MaxV,
																		 uint LenV, uint LenD);
											clsGauge2			(clsGauge2 const &ToCpy);
											~clsGauge2		();

			clsGauge2			&	operator =		(clsGauge2 const &ToCpy);
				//	virtual	clsVisiGauge
			void						ReDraw				(sResOut const &Resource);
			void						SetCur				(long Val);
			DCL_NAME_OF;
	};

	#ifndef		__DEBUG
		#include		"GAUGE_2.inl"
	#endif

#endif		//__GAUGE_2