.AUTODEPEND

.PATH.obj = ..\EXE

#		*Translator Definitions*
CC = bcc +2CAM_D.CFG
TASM = TASM
TLIB = tlib
TLINK = tlink
LIBPATH = D:\BORLANDC\LIB
INCLUDEPATH = I:;J:;K:;L:\BLANK;L:\S_F;L:\INTERACT;L:\VECTOR;L:\IN_OUT;L:\STRING;L:\COMMON;L:\DB;L:\HT;L:\TREE;L:\EXPRESS;L:\VECTOR\BIG


#		*Implicit Rules*
.c.obj:
  $(CC) -c {$< }

.cpp.obj:
  $(CC) -c {$< }

#		*List Macros*


EXE_dependencies =  \
 2cam.obj \
 tm_2cam.obj \
 btree.obj \
 btreeinn.obj \
 btreelfn.obj \
 btreenod.obj \
 indexkey.obj \
 str_key.obj \
 queue.obj \
 prior_qu.obj \
 prior_it.obj \
 sys_even.obj \
 str_even.obj \
 srcevent.obj \
 kbd_even.obj \
 kbd_drv.obj \
 folder.obj \
 event.obj \
 driver.obj \
 post.obj \
 interact.obj \
 sortitem.obj \
 multrect.obj \
 points.obj \
 dt_handl.obj \
 desk_top.obj \
 ht_page.obj \
 ht_handl.obj \
 dt_item.obj \
 ht_item.obj \
 achoice.obj \
 menu.obj \
 l_menu.obj \
 df_size.obj \
 df_util.obj \
 df_find.obj \
 do_box.obj \
 ems_file.obj \
 image.obj \
 statline.obj \
 display.obj \
 win_out.obj \
 sub_win.obj \
 fix_str.obj \
 strf_cnv.obj \
 as_maxle.obj \
 abs_tree.obj \
 at_build.obj \
 at_cscan.obj \
 at_file.obj \
 at_dscan.obj \
 tree.obj \
 ..\..\..\usr_lib\3lib_d.lib \
 ..\..\..\..\tc\usr_lib\lmy_lib.lib

#		*Explicit Rules*
..\exe\2cam_d.exe: 2cam_d.cfg $(EXE_dependencies)
  $(TLINK) /v/x/c/d/C/L$(LIBPATH) @&&|
c0l.obj+
..\exe\2cam.obj+
..\exe\tm_2cam.obj+
..\exe\btree.obj+
..\exe\btreeinn.obj+
..\exe\btreelfn.obj+
..\exe\btreenod.obj+
..\exe\indexkey.obj+
..\exe\str_key.obj+
..\exe\queue.obj+
..\exe\prior_qu.obj+
..\exe\prior_it.obj+
..\exe\sys_even.obj+
..\exe\str_even.obj+
..\exe\srcevent.obj+
..\exe\kbd_even.obj+
..\exe\kbd_drv.obj+
..\exe\folder.obj+
..\exe\event.obj+
..\exe\driver.obj+
..\exe\post.obj+
..\exe\interact.obj+
..\exe\sortitem.obj+
..\exe\multrect.obj+
..\exe\points.obj+
..\exe\dt_handl.obj+
..\exe\desk_top.obj+
..\exe\ht_page.obj+
..\exe\ht_handl.obj+
..\exe\dt_item.obj+
..\exe\ht_item.obj+
..\exe\achoice.obj+
..\exe\menu.obj+
..\exe\l_menu.obj+
..\exe\df_size.obj+
..\exe\df_util.obj+
..\exe\df_find.obj+
..\exe\do_box.obj+
..\exe\ems_file.obj+
..\exe\image.obj+
..\exe\statline.obj+
..\exe\display.obj+
..\exe\win_out.obj+
..\exe\sub_win.obj+
..\exe\fix_str.obj+
..\exe\strf_cnv.obj+
..\exe\as_maxle.obj+
..\exe\abs_tree.obj+
..\exe\at_build.obj+
..\exe\at_cscan.obj+
..\exe\at_file.obj+
..\exe\at_dscan.obj+
..\exe\tree.obj
..\exe\2cam_d
		# no map file
..\..\..\usr_lib\3lib_d.lib+
..\..\..\..\tc\usr_lib\lmy_lib.lib+
graphics.lib+
emu.lib+
mathl.lib+
cl.lib
|


#		*Individual File Dependencies*
2cam.obj: 2cam_d.cfg 2cam.cpp 

tm_2cam.obj: 2cam_d.cfg tm_2cam.cpp 

btree.obj: 2cam_d.cfg l:\s_f\btree.cpp 
	$(CC) -c l:\s_f\btree.cpp

btreeinn.obj: 2cam_d.cfg l:\s_f\btreeinn.cpp 
	$(CC) -c l:\s_f\btreeinn.cpp

btreelfn.obj: 2cam_d.cfg l:\s_f\btreelfn.cpp 
	$(CC) -c l:\s_f\btreelfn.cpp

btreenod.obj: 2cam_d.cfg l:\s_f\btreenod.cpp 
	$(CC) -c l:\s_f\btreenod.cpp

indexkey.obj: 2cam_d.cfg l:\s_f\indexkey.cpp 
	$(CC) -c l:\s_f\indexkey.cpp

str_key.obj: 2cam_d.cfg l:\s_f\str_key.cpp 
	$(CC) -c l:\s_f\str_key.cpp

queue.obj: 2cam_d.cfg l:\vector\queue.cpp 
	$(CC) -c l:\vector\queue.cpp

prior_qu.obj: 2cam_d.cfg l:\vector\prior_qu.cpp 
	$(CC) -c l:\vector\prior_qu.cpp

prior_it.obj: 2cam_d.cfg l:\vector\prior_it.cpp 
	$(CC) -c l:\vector\prior_it.cpp

sys_even.obj: 2cam_d.cfg l:\interact\sys_even.cpp 
	$(CC) -c l:\interact\sys_even.cpp

str_even.obj: 2cam_d.cfg l:\interact\str_even.cpp 
	$(CC) -c l:\interact\str_even.cpp

srcevent.obj: 2cam_d.cfg l:\interact\srcevent.cpp 
	$(CC) -c l:\interact\srcevent.cpp

kbd_even.obj: 2cam_d.cfg l:\interact\kbd_even.cpp 
	$(CC) -c l:\interact\kbd_even.cpp

kbd_drv.obj: 2cam_d.cfg l:\interact\kbd_drv.cpp 
	$(CC) -c l:\interact\kbd_drv.cpp

folder.obj: 2cam_d.cfg l:\interact\folder.cpp 
	$(CC) -c l:\interact\folder.cpp

event.obj: 2cam_d.cfg l:\interact\event.cpp 
	$(CC) -c l:\interact\event.cpp

driver.obj: 2cam_d.cfg l:\interact\driver.cpp 
	$(CC) -c l:\interact\driver.cpp

post.obj: 2cam_d.cfg l:\interact\post.cpp 
	$(CC) -c l:\interact\post.cpp

interact.obj: 2cam_d.cfg l:\interact\interact.cpp 
	$(CC) -c l:\interact\interact.cpp

sortitem.obj: 2cam_d.cfg l:\common\sortitem.cpp 
	$(CC) -c l:\common\sortitem.cpp

multrect.obj: 2cam_d.cfg l:\common\multrect.cpp 
	$(CC) -c l:\common\multrect.cpp

points.obj: 2cam_d.cfg l:\common\points.cpp 
	$(CC) -c l:\common\points.cpp

dt_handl.obj: 2cam_d.cfg l:\ht\dt_handl.cpp 
	$(CC) -c l:\ht\dt_handl.cpp

desk_top.obj: 2cam_d.cfg l:\ht\desk_top.cpp 
	$(CC) -c l:\ht\desk_top.cpp

ht_page.obj: 2cam_d.cfg l:\ht\ht_page.cpp 
	$(CC) -c l:\ht\ht_page.cpp

ht_handl.obj: 2cam_d.cfg l:\ht\ht_handl.cpp 
	$(CC) -c l:\ht\ht_handl.cpp

dt_item.obj: 2cam_d.cfg l:\ht\dt_item.cpp 
	$(CC) -c l:\ht\dt_item.cpp

ht_item.obj: 2cam_d.cfg l:\ht\ht_item.cpp 
	$(CC) -c l:\ht\ht_item.cpp

achoice.obj: 2cam_d.cfg l:\ht\achoice.cpp 
	$(CC) -c l:\ht\achoice.cpp

menu.obj: 2cam_d.cfg l:\ht\menu.cpp 
	$(CC) -c l:\ht\menu.cpp

l_menu.obj: 2cam_d.cfg l:\ht\l_menu.cpp 
	$(CC) -c l:\ht\l_menu.cpp

df_size.obj: 2cam_d.cfg l:\in_out\df_size.cpp 
	$(CC) -c l:\in_out\df_size.cpp

df_util.obj: 2cam_d.cfg l:\in_out\df_util.cpp 
	$(CC) -c l:\in_out\df_util.cpp

df_find.obj: 2cam_d.cfg l:\in_out\df_find.cpp 
	$(CC) -c l:\in_out\df_find.cpp

do_box.obj: 2cam_d.cfg l:\in_out\do_box.cpp 
	$(CC) -c l:\in_out\do_box.cpp

ems_file.obj: 2cam_d.cfg l:\in_out\ems_file.cpp 
	$(CC) -c l:\in_out\ems_file.cpp

image.obj: 2cam_d.cfg l:\in_out\image.cpp 
	$(CC) -c l:\in_out\image.cpp

statline.obj: 2cam_d.cfg l:\in_out\statline.cpp 
	$(CC) -c l:\in_out\statline.cpp

display.obj: 2cam_d.cfg l:\in_out\display.cpp 
	$(CC) -c l:\in_out\display.cpp

win_out.obj: 2cam_d.cfg l:\in_out\win_out.cpp 
	$(CC) -c l:\in_out\win_out.cpp

sub_win.obj: 2cam_d.cfg l:\in_out\sub_win.cpp 
	$(CC) -c l:\in_out\sub_win.cpp

fix_str.obj: 2cam_d.cfg l:\string\fix_str.cpp 
	$(CC) -c l:\string\fix_str.cpp

strf_cnv.obj: 2cam_d.cfg l:\string\strf_cnv.cpp 
	$(CC) -c l:\string\strf_cnv.cpp

as_maxle.obj: 2cam_d.cfg l:\string\as_maxle.cpp 
	$(CC) -c l:\string\as_maxle.cpp

abs_tree.obj: 2cam_d.cfg l:\tree\abs_tree.cpp 
	$(CC) -c l:\tree\abs_tree.cpp

at_build.obj: 2cam_d.cfg l:\tree\at_build.cpp 
	$(CC) -c l:\tree\at_build.cpp

at_cscan.obj: 2cam_d.cfg l:\tree\at_cscan.cpp 
	$(CC) -c l:\tree\at_cscan.cpp

at_file.obj: 2cam_d.cfg l:\tree\at_file.cpp 
	$(CC) -c l:\tree\at_file.cpp

at_dscan.obj: 2cam_d.cfg l:\tree\at_dscan.cpp 
	$(CC) -c l:\tree\at_dscan.cpp

tree.obj: 2cam_d.cfg l:\tree\tree.cpp 
	$(CC) -c l:\tree\tree.cpp

#		*Compiler Configuration File*
2cam_d.cfg: 2cam_d.mak
  copy &&|
-ml
-ff-
-K
-C
-j50
-g0
-v
-O
-Oe
-Ob
-Z
-k-
-d
-b-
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
-n..\EXE
-I$(INCLUDEPATH)
-L$(LIBPATH)
-D__DEBUG;__CPU_TYPE=3
| 2cam_d.cfg


