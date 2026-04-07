//		T_Pan.cpp		(c) T & R (WA) ■ Донецк, 19970
//
//		Панель для камеры
//

#define		__TIMED
#include		"Main.hpp"

#include		"Cam_Pan.hpp"
#include		"Ini_File.hpp"

int
main (/*uint QntArgs, char const *Args []*/)
{
	uint									RetCode = 0;
	clsIniFile						Ini ("Camera.ini");
	clsCamPanel						Pan;
	clsString							Sect ("Panel");

		if ( NOT Pan.InitFrom (Ini, Sect) )
			FatalError ("Не проинициализировали из файла '%s' секцию '%s'",
									STR (Ini.GetName ()), STR (Sect));

		if ( NOT Pan.Show () )
			FatalError ("Не смогли показать");

		Wait ();

		return RetCode;
}
/*
#include		"Sub_Win.hpp"
#include		"Ini_File.hpp"
#include		"Str_Form.hpp"
#include		"StrToInt.hpp"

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

int
main (/*uint QntArgs, char const *Args []*/)
{
	uint									RetCode = 0;
	clsWinOut							Win;
	clsPalette						Pal;
	clsWinOut::eBoxType		Frame;
	clsIniFile						Ini ("Camera.ini");
	clsStrForm						Buf (20, 20), Temp (20, 20);

		Buf = Ini.GetVal ("Panel", "Place");

		uint				Lf = NextInt (Buf, Temp),
								Tp = NextInt (Buf, Temp),
								Wd = NextInt (Buf, Temp),
								Hg = NextInt (Buf, Temp);

		InitPalette (Pal, (Buf = Ini.GetVal ("Panel", "Palette")), Temp);
		Win.SetPalette (Pal);

		Frame = FrameByName ((Buf = Ini.GetVal ("Panel", "Frame")));

		Win.SetTitle ((Buf = Ini.GetVal ("Panel", "Title")), Frame);

		if ( NOT Win.Open (Lf, Tp, Wd, Hg) )
			FatalError ("Невозможно открыть окно (Lf %d, Tp %d, Wd %d, Hg %d)",
									Lf, Tp, Wd, Hg);

/*
	clsSubWin			Sub (Win, 1, 1, 10, 5);

		if ( NOT Sub.Open () )
			FatalError ("Невозможно открыть под-окно");
*/
		Win.Out ("Вывод в основное окно");
		Wait ();

/*
		Sub.Out ("Вывов в под-окно");
		Wait ();
*/
		return RetCode;
}
*/