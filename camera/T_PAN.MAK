.AUTODEPEND

.PATH.obj = ..\COMPL

#		*Translator Definitions*
CC = bcc +T_PAN.CFG
TASM = TASM
TLIB = tlib
TLINK = tlink
LIBPATH = D:\BORLANDC\LIB
INCLUDEPATH = I:;J:;K:;L:\BLANK;L:\S_F;L:\INTERACT;L:\VECTOR;L:\IN_OUT;L:\STRING;L:\COMMON;L:\DB;L:\HT;L:\TREE;L:\EXPRESS


#		*Implicit Rules*
.c.obj:
  $(CC) -c {$< }

.cpp.obj:
  $(CC) -c {$< }

#		*List Macros*


EXE_dependencies =  \
 t_pan.obj \
 cam_pan.obj \
 gauge_2.obj \
 tm_t_pan.obj \
 ini_file.obj \
 strtoint.obj \
 v_gauge.obj \
 l:\ht\lib\3lib_.lib \
 ..\..\..\usr_lib\3lib_.lib \
 ..\..\..\..\tc\usr_lib\lmy_lib.lib

#		*Explicit Rules*
..\compl\t_pan.exe: t_pan.cfg $(EXE_dependencies)
  $(TLINK) /v/x/c/d/C/L$(LIBPATH) @&&|
c0l.obj+
..\compl\t_pan.obj+
..\compl\cam_pan.obj+
..\compl\gauge_2.obj+
..\compl\tm_t_pan.obj+
..\compl\ini_file.obj+
..\compl\strtoint.obj+
..\compl\v_gauge.obj
..\compl\t_pan
		# no map file
l:\ht\lib\3lib_.lib+
..\..\..\usr_lib\3lib_.lib+
..\..\..\..\tc\usr_lib\lmy_lib.lib+
graphics.lib+
emu.lib+
mathl.lib+
cl.lib
|


#		*Individual File Dependencies*
t_pan.obj: t_pan.cfg t_pan.cpp 

cam_pan.obj: t_pan.cfg cam_pan.cpp 

gauge_2.obj: t_pan.cfg gauge_2.cpp 

tm_t_pan.obj: t_pan.cfg tm_t_pan.cpp 

ini_file.obj: t_pan.cfg l:\in_out\ini_file.cpp 
	$(CC) -c l:\in_out\ini_file.cpp

strtoint.obj: t_pan.cfg l:\s_f\strtoint.cpp 
	$(CC) -c l:\s_f\strtoint.cpp

v_gauge.obj: t_pan.cfg l:\ht\v_gauge.cpp 
	$(CC) -c l:\ht\v_gauge.cpp

#		*Compiler Configuration File*
t_pan.cfg: t_pan.mak
  copy &&|
-ml
-ff-
-C
-j50
-g255
-N
-v
-G
-O
-Og
-Oe
-Om
-Ov
-Ol
-Ob
-Op
-Oi
-Z
-k-
-d
-vi-
-wbbf
-wpin
-wamb
-wamp
-wasm
-wpro
-wcln
-wdef
-w-pia
-wsig
-wnod
-wstv
-wucp
-wuse
-weas
-wpre
-n..\COMPL
-I$(INCLUDEPATH)
-L$(LIBPATH)
-D_DEBUG;__CPU_TYPE=3
| t_pan.cfg


