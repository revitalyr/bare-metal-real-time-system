//		CAM_PAN.hpp		(c) T & R (WA) þ ฎญฅๆช, 19970

#ifndef		__CAM_PAN
	#define		__CAM_PAN

	#ifndef		__DEFS
		#include		"DEFS.hpp"
	#endif		//__DEFS

	#ifndef		__DESK_TOP
		#include		"DESK_TOP.hpp"
	#endif		//__DESK_TOP

	#ifndef		__WIN_OUT
		#include		"WIN_OUT.hpp"
	#endif		//__WIN_OUT

	#ifdef		__TEMPLATE_MODULE
		#ifndef		__INI_FILE
			#include		"INI_FILE.hpp"
		#endif		//__INI_FILE
		#ifndef		__STRTOINT
			#include		"STRTOINT.hpp"
		#endif		//__STRTOINT
		#ifndef		__INTERACT
			#include		"INTERACT.hpp"
		#endif		//__INTERACT
		#ifndef		__STATLINE
			#include		"STATLINE.hpp"
		#endif		//__STATLINE
	#else
		REFCLASS	(clsIniFile);
	#endif		//__TEMPLATE_MODULE

	REFCLASS	(clsGauge2);
	REFCLASS	(clsStrForm);

	DEFCLASS	clsCamPanel
						:	public clsDeskTop, protected	clsWinOut
	{
		//อออออออออออออออออออออออออ  ’จฏ๋    อออออออออออออออออออออออออออ
		public:
		//อออออออออออออออออออออออออ   ญญ๋ฅ  อออออออออออออออออออออออออออ
		private:
			clsGauge2			*	ReqPr,
										*	CurPr,
										*	CurTime;
			long						MinPr, MaxPr;
		protected:
		//อออออออออออออออออออออออออ  ฅโฎค๋  อออออออออออออออออออออออออออ
		private:
		protected:
			clsGauge2			*	InitGauge		(clsIniFile &Ini,
																	 clsString const &SectionName,
																	 clsString const &GaugeName,
																	 clsStrForm &Buf, clsStrForm &Temp);
		public:
										clsCamPanel		();
										clsCamPanel		(clsCamPanel const &ToCpy);
										~clsCamPanel	();

			clsCamPanel	&	operator =		(clsCamPanel const &ToCpy);

			Boolean				InitFrom			(clsIniFile &Ini,
																	 clsString const &SectionName);
			Boolean				Show					();
			DCL_NAME_OF;
	};

	#ifndef		__DEBUG
		#include		"CAM_PAN.inl"
	#endif

#endif		//__CAM_PAN