//		TMR_SR.hpp		(c) T & R (WA) þ ฎญฅๆช, 19940
//    กเ กฎโ็จช โ ฉฌฅเญฎฃฎ แฎก๋โจ๏.

#ifndef		__TMR_SR
	#define		__TMR_SR

	#ifndef		__TMR_SERV
		#include		"TMR_SERV.hpp"
	#endif		__TMR_SERV

	class		clsTmrSR
	{
		//อออออออออออออออออออออออออ  ’จฏ๋    อออออออออออออออออออออออออออ
		public:
		//อออออออออออออออออออออออออ   ญญ๋ฅ  อออออออออออออออออออออออออออ
		private:
		protected:
		//อออออออออออออออออออออออออ  ฅโฎค๋  อออออออออออออออออออออออออออ
		private:
		protected:
											clsTmrSR ();		//	—โฎ ก๋ ญฅฏฎข คญฎ แฎงค ข โ์ ก๋ซฎ

		#ifdef		__DEBUG
			virtual char const	*	NameOf () const;
		#endif
		public:
//											~clsTmrSR ();
			virtual Boolean   Action (clsTimeServ::tTime CurTime) ABSTRACT;
	};

	#ifndef		__DEBUG
		#include		"TMR_SR.inl"
	#endif

#endif		__TMR_SR