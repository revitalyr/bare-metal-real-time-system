//		TMR_EV.cpp		(c) T & R, N (WA) ■ Донецк, 19940

#include		"TMR_EV.hpp"
#include		"TMR_EV.inl"



	#ifdef		__DEBUG
		//──────────────────  pure virtual function  ───────────────────
		#pragma		warn		-rvl

		void clsTmrEvent::
		Action (void)
		{
		 FatalError ("Вызов абстрактного метода clsTmrEvent::Action (void *).");
		}

		#pragma		warn		+rvl

	#endif		__DEBUG

