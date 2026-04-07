#include     "TMR_SR.HPP"

	#ifndef		__V_PTR
		#include		"V_PTR.hpp"
	#endif		__V_PTR

struct sTestTmr
	 :public clsTmrSR
{
	Boolean               Active;
	ulong                 Time;
	clsTimeServ::tIdHandl IdTmr;
	clsTimeServ *         Sheduler;

		 sTestTmr(clsTimeServ * S);
		~sTestTmr();
					Boolean IsActive() const;
	virtual Boolean Start   ();
	virtual Boolean Stop    ();
	Boolean Action  (clsTimeServ::tTime CurTime);

#ifdef		__DEBUG
	uint         Entry;
	virtual char const * Info       ();
#endif
};

struct sTestUnit
		: public sTestTmr
{
 clsVectP <sTestTmr>  WorkSet;
				 sTestUnit (clsTimeServ * S);
				~sTestUnit ();
 uint    CreateNext (ulong TimeSlice);
 Boolean Action     (clsTimeServ::tTime CurTime);
};

struct sSheduler
		: public clsTimeServ
{
	 sSheduler (uint IntNo, Boolean CallOrig,
							uint MaxHandles);
		Boolean RealStart () {return TRUE;};
		Boolean RealStop  () {return TRUE;};
};

#define MAX_SV 20
struct sWatchDog
		: public sTestTmr
{
 clsVectP <sTestTmr> UnderSV;
				 sWatchDog  (clsTimeServ * S);
 Boolean Action     (clsTimeServ::tTime CurTime);
#ifdef		__DEBUG
	virtual char const * Info       ();
#endif
};