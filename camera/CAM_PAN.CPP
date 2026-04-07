//		Cam_Pan.cpp		(c) T & R (WA) ş „®­¥æª, 19970

#include		"Cam_Pan.hpp"
#include		"Cam_Pan.inl"

#include		"Str_Form.hpp"
#include		"Ini_File.hpp"
#include		"StrToInt.hpp"
#include		"Gauge_2.hpp"
#include		"Res_Out.hpp"
#include		"Points.hpp"

LOCAL	clsStrForm		BufT (80, 20);

//----------------------------------------------------------------------
static	int
ColorByName (clsString const &ColorPair)
{
	LOCAL	sStrTbl					Pairs [] =
		{
			{	"Black",			Black				},		{	"Blue",					Blue					},
			{	"Green",			Green				},    {	"Cyan",					Cyan					},
			{	"Red",				Red					},    {	"Magenta",			Magenta				},
			{	"Brown",			Brown				},    {	"LightGray",		LightGray			},
			{	"DarkGray",		DarkGray		},    {	"LightBlue",		LightBlue			},
			{	"LightGreen",	LightGreen	},    {	"LightCyan",		LightCyan			},
			{	"LightRed",		LightRed		},    {	"LightMagenta",	LightMagenta	},
			{	"Yellow",			Yellow			},		{	"White",				White					},
			{	NULL											}
		};
	LOCAL	clsStrToInt			Dict (Black, Pairs);
	LOCAL	clsStrForm			Fore, Back;

		(Fore = ColorPair).Extract (NIL, '|', NIL, Back);

		return (Dict [Back.AllTrim ()] << 8) | Dict [Fore.AllTrim ()];
}

static	clsWinOut::eBoxType
FrameByName (clsString const &FrameName)
{
	LOCAL	sStrTbl					Pairs [] =
		{
			{	"None",		clsWinOut::BT_None		},
			{	"Single",	clsWinOut::BT_Single	},
			{	"Double",	clsWinOut::BT_Double	},
			{	NULL														}
		};
	LOCAL	clsStrToInt			Dict (clsWinOut::BT_None, Pairs);

		return clsWinOut::eBoxType (Dict [FrameName]);
}

static	int
NextInt (clsStrForm &Buf, clsStrForm &Temp)
{
	return Buf.Extract (NIL, ',', NIL, Temp).StrToInt ();
}

static	long
NextLong (clsStrForm &Buf, clsStrForm &Temp)
{
	return Buf.Extract (NIL, ',', NIL, Temp).StrToLong ();
}

static	void
InitPalette (clsPalette &Pal, clsStrForm &Buf, clsStrForm &Temp)
{
	int			C;

		for (uint i = CV_WINDOW; i < CV_QUANT; i++)
			if ( NOT Buf.IsEmpty () )
				if ( NOT Buf.Extract (NIL, ',', NIL, Temp).AllTrim ().IsEmpty ()	AND
						 (C = ColorByName (Temp)) != Black															)
					Pal [i] = C;
				else ;
			else
				break;
}

//------------------------------------------------------------------------
class		sPanLining
				: public	clsDT_Item
{
		public:
								sPanLining ();
			void			ReDraw (sResOut const &Resource);
};

sPanLining::
sPanLining ()
					: clsDT_Item (eDTI_Type (101), 0, 1)
{
}

void	sPanLining::
ReDraw (sResOut const &Resource)
{
	tTarget	const	&	Targ = Resource.Targ;
	uint						Hg = Targ.Area.Dim.Hg;

		if ( Hg > 0 )
		{
			clsDirOut		&	Dev = Resource.Dev;
			uint					x = Targ.Base.x,
										y = Targ.Base.y,
										Offs = Targ.Area.Base.x,
//										is = Targ.Area.Base.y,
										W = Targ.Area.Dim.Wd;

			Dev.SetPalCol (CV_FILL);

			for (uint i = 0; i < Hg; i++)
				Dev.PosOut (x, y++, BufT.Set ("", Offs, W), W);
		}
}

LOCAL	sPanLining		PanLining;
//ÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄ´  public-¬¥â®¤ë  ÃÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄ¿

clsCamPanel::
clsCamPanel ()
						: clsDeskTop (&PanLining)
{
		ChangeDevOut (this);
		ReqPr = CurPr = CurTime = NULL;
		MinPr = MaxPr = 0;
}

clsCamPanel::
~clsCamPanel ()
{
//	DELETE_ (ReqPr);			DELETE_ (CurPr);				DELETE_ (CurTime);
}

Boolean	clsCamPanel::
InitFrom (clsIniFile &Ini, clsString const &SectionName)
{
	Boolean							Ok = Ini.IsOk ();

		if ( Ok )
		{
			clsStrForm			Buf (20, 20), Temp (20, 20);
			eBoxType				Frame;
			uint						Lf, Tp, Wd, Hg, Len;

			Buf = Ini.GetVal (SectionName, "Place");

			Lf = NextInt (Buf, Temp);									Tp = NextInt (Buf, Temp);
			Wd = NextInt (Buf, Temp);									Hg = NextInt (Buf, Temp);

			SetPlane (OnPlace, Lf, Tp, Wd, Hg);

			InitPalette (Pal, (Buf = Ini.GetVal (SectionName, "Palette")), Temp);

			Frame = FrameByName ((Buf = Ini.GetVal (SectionName, "Frame")));

			SetTitle ((Buf = Ini.GetVal (SectionName, "Title")), Frame);

			Buf = Ini.GetVal (SectionName, "Pressure");
			MinPr = NextLong (Buf, Temp);							MaxPr = NextLong (Buf, Temp);

			ReqPr = InitGauge (Ini, SectionName, "ReqGauge", Buf, Temp);
			CurPr = InitGauge (Ini, SectionName, "CurGauge", Buf, Temp);
		}

		return Ok;
}

Boolean	clsCamPanel::
Show ()
{
	Boolean			Ok = IsOpening ();

		if ( NOT Ok )
		{
//			if ( ReqPr )							Ok = ReqPr->Init ("", MinPr, MaxPr);

			Ok = Open ();
			if ( Ok )
			{
				ExecCmd (INIT);								ExecCmd (ACTIVATE);
			}
		}
		else
			Ok = Ok AND ReDraw ();

//		Ok = Ok AND (NOT ReqPr OR ReqPr->Show ());

		return Ok;
}

//ÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄ´  protected-¬¥â®¤ë  ³ÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄ¿

clsGauge2	*	clsCamPanel::
InitGauge (clsIniFile &Ini, clsString const &SectionName,
					 clsString const &GaugeName, clsStrForm &Buf, clsStrForm &Temp)
{
	clsGauge2			*	Gauge = NULL;
	uint						Lf, Tp, Wd, Hg, LenV, LenD;

		Buf = Ini.GetVal (SectionName, GaugeName);
		Lf = NextInt (Buf, Temp);							Tp = NextInt (Buf, Temp);
		LenV = NextInt (Buf, Temp);						LenD = NextInt (Buf, Temp);

		Gauge = new clsGauge2 (MinPr, MaxPr, LenV, LenD);
		Add (Lf, Tp, Gauge);

		return Gauge;
}
//ÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄ´  private-¬¥â®¤ë  ÃÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄ¿

#ifdef		__DEBUG
	char const *	clsCamPanel::
	NameOf () const
	{
		return ClassN;
	}

	//ÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄ  pure virtual function  ÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄ
	#pragma		warn		-rvl

	//	FatalError ("%s%s %s", ClassN, NameOf (), PureV);

	#pragma		warn		+rvl
#endif		__DEBUG
