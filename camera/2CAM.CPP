//		2Cam.cpp		(c) T & R (WA) ■ Донецк, 19970
//
//		Двух-камерный агрегат
//

#define		__TIMED
#include		"Main.hpp"

#include		<conio.h>

#include		"Str_Form.hpp"
#include		"Win_Out.hpp"
#include		"StatLine.hpp"
#include		"Menu.hpp"
#include		"L_Menu.hpp"
#include		"Fix_Str.hpp"

#define		VERSION										"v1.00 alpha"

clsFixedStrs			Msgs ("2Cam");

#define			E_STR( x )								Msgs.String (x)
#define			ERR_MSG( x )							{	LOCAL		char	mMsg [] = x;	\
																				ErrorMsg (E_STR (mMsg));			}
//-----------------------------------------------------------------------
static	clsMenu::eStrategy	_EXPF
EnterPat (void * /*Tie*/)
{
//	clsPatient		Patient;

//		 Patient.Create ();

		ERR_MSG ("mNotReal");
		return clsMenu::INPLACE;
}

static	clsMenu::eStrategy	_EXPF
ViewPat (void * /*Tie*/)
{
		ERR_MSG ("mNotReal");
/*
		if ( clsPatient::Open () )
		{
			clsVectInt		IdDoc, IdInst;
			clsArrStr			Names;
			int						IdPat;

			while ( (IdPat = clsPatient::Browse (0)) > 0 )
			{
				if ( clsDocs::Open (FALSE, FALSE)	AND
						 clsDocs::GetFilledDocs (IdPat, IdDoc, IdInst, Names) )
				{
					clsWinOut 		Win;
					int						Doc;
					clsBlank			Blank;
					clsAChoice		ChDocs (Msg.String ("mTitleFlDoc"), Names);

					while ( (Doc = ChDocs.Choice (Win)) >= 0 )
						if ( clsDocs::GetInstance (IdDoc [Doc], IdInst [Doc], Blank) )
						{
							Blank.Open ();			Blank.View ();				Blank.Close ();
						}

					clsDocs::Close ();
				}
				else
					ErrorMsg (Msg.String ("mErrReadDocs"));
			}

			clsPatient::Close ();
		}
		else
			ErrorMsg (Msg.String ("mPatNotOpen"));
*/

		return clsMenu::INPLACE;
}

static	clsMenu::eStrategy	_EXPF
EditPat (void * /*Tie*/)
{
		ERR_MSG ("mNotReal");
/*
		if ( clsPatient::Open () )
		{
			int				IdPat;

			while ( TRUE )
				if ( (IdPat = clsPatient::Browse (0)) > 0 )
				{
					if ( clsDocs::Open (FALSE, TRUE) )
					{
						int		IdDoc = clsDocs::Choice (Msg.String ("mTitleChDoc"));

						if ( IdDoc > 0 )
						{
							if ( NOT clsDocs::Enter (IdPat, IdDoc) )
								ErrorMsg (Msg.String ("mErrEnterDoc"));
						}

						clsDocs::Close ();
					}
					else
						ErrorMsg (Msg.String ("mDocsNotOpen"));
				}
				else
					break;

			clsPatient::Close ();
		}
		else
			ErrorMsg (Msg.String ("mPatNotOpen"));
*/

		return clsMenu::INPLACE;
}

static	clsMenu::eStrategy	_EXPF
CheckOutPat (void * /*Tie*/)
{
		ERR_MSG ("mNotReal");

		return clsMenu::INPLACE;
}

//-----------------------------------------------------------------------
static	clsMenu::eStrategy	_EXPF
DoProc (void * /*Tie*/)
{
		ERR_MSG ("mNotReal");

		return clsMenu::INPLACE;
}

//-----------------------------------------------------------------------
#include			"Arr_Str.hpp"

static	clsMenu::eStrategy  _EXPF
sysInfo (void * /*Tie*/)
{
	clsWinOut						w;
	uint								L, Hg,
											Wd = 0;
	clsStatLine					StatLine;
	clsStrForm					Text, Temp;
	clsArrStr						Lines;
	LOCAL	char					msInfo [] = "mInfo",
											mVers  [] = VERSION;

		Text.Convert (E_STR (msInfo), mVers);
		StatLine.Print (E_STR ("mPressAnyKey"));

		while ( NOT Text.IsEmpty () )
		{
			uint		i = Lines.Add (Text.Extract (NIL, '\n', NIL, Temp).AllTrim (),
														 TRUE);

			if ( (L = Lines [i].StrLen ()) > Wd )
				Wd = L;
		}

		Hg = Min (19u, Lines.GetDim () + 2);

		w.OpenCenter (Wd + 4, Hg);
		w.SetTitle ("Инфо", w.BT_Double);

		for (uint i = 0; i < Lines.GetDim (); i++)
			w.OutCenter (i, Lines [i]);

//		Wait ();
		getch ();

		return clsMenu::INPLACE;
}

//-----------------------------------------------------------------------
static	clsMenu::eStrategy	_EXPF
Exit (void * /*Tie*/)
{
	STATIC_FAR	char			mEndTitle		[] = "Конец работы";

	return QstYesNo (mEndTitle, E_STR ("mEnd")) ? clsMenu::DIRECT_UP
																							: clsMenu::INPLACE;
}

//-----------------------------------------------------------------------
LOCAL		clsMenu::sDiscript		SysMenu [] =
{
	{	1,   "Назначения",         									NULL, 				FALSE					},
	{   2,   "Регистрация пациента",							EnterPat, 		TRUE					},
	{		2,   "Корректировка назначения",					EditPat, 			TRUE					},
	{		2,   "Просмотр",        									ViewPat, 			TRUE					},
	{		2,   "Выписка",          									CheckOutPat, 	TRUE					},
	{ 1,   "Процедура",		       									DoProc,				TRUE 					},
	{ 1,   "Инфо",          											sysInfo, 			TRUE					},
	{ 1,   "Конец работы",  								   		Exit,  				FALSE					},
	{0}
};

//-----------------------------------------------------------------------
LOCAL		clsString		Title (" Negative pressure procedure. " VERSION " "
																 "       ■ (c) T & R (WA) ■ Donetsk-1997");

LOCAL		clsWinOut *
MakeFullScreen ()
{
/*
	clsBlFldString			ForceLinkString (0, 0);
	clsBlFldSimple			ForceLinkSimple (0, 0);
	clsBlFldDate				ForceLinkDate (0, 0);
	clsBlFldChoice			ForceLinkChoice (0, 0);
*/
	clsWinOut					*	Win = new clsWinOut;

		if ( Win->OpenCenter (1000, 1000) )
		{
			uint						Wd = Win->GetWidth (),
											Hg = Win->GetHigh ();
			clsStrForm			Line ("░", Wd);

			Line.Fill ('░', 0, Wd);					Win->SetPalCol (CV_UNSEL);

			for (uint y = 0; y < Hg; y++)
				Win->PosOut (0, y, Line);

			Win->PosOut (0, 0, Title.ReSize (Wd));
		}
		else
		{
			delete	Win;										Win = NULL;
		}

		return Win;
}

//-----------------------------------------------------------------------
int
main (/*uint QntArgs, char const *Args []*/)
{
	uint							RetCode = 0;
	uint							x = wherex (),
										y = wherey ();
	clsWinOut				*	MainScreen = MakeFullScreen ();

//		ClrFlagMemD (FDM_CheckFree);

		if ( MainScreen )
		{
			clsMenu				Menu (SysMenu);
			clsStatLine		StatLine;

			Msgs.CreateIndex ();

			StatLine.Print (E_STR ("mLoading"));

			if ( MainScreen /*AND clsPatient::Open (Cfg.NamePatientDB)*/ )
			{
/*
				clsAttrib::SetErrHandler (DB_ErrHandl, NULL);
				clsRemainder::SetErrHandler (DB_ErrHandl, NULL);
				clsDiagnos::SetErrHandler (DB_ErrHandl, NULL);
				clsPatient::SetErrHandler (DB_ErrHandl, NULL);
*/
				Menu.Run (clsMenu::EscDisabled);
				StatLine.Print (E_STR ("mStoring"));
//				clsPatient::Close ();
			}
			else
				FatalError ("Screen failed");
		}

		delete MainScreen;

		cPutMsg (x, y, "\n%s\n", STR (Title));

	return RetCode;
}