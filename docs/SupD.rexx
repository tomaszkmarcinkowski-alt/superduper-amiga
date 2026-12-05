/*

Script ARexx which interfaces SuperDuper to the CLI. It parses an AmigaDOS-like
template, starts SuperDuper and sends a series of commands which configure
correctly the program.

Copyright (C) 1993 Sebastiano Vigna

$VER: SD.rexx 1.0 (27.11.93)

*/

options results

parse arg ,
	'verify' verify . ,
	'date' date . ,
	'comp' comp . ,
	'printerrors' printerrors . ,
	'incname' incname . ,
	'ffs' ffs . ,
	'intl' intl . ,
	'dircache' dircache . ,
	'talk' talk . ,
	'auto' auto . ,
	'label' label . ,
	'filename' filename . ,
	'xpklib' xpklib . ,
	'vdname' vdname . ,
	'vdunit' vdunit . ,
	'retry' retry . ,
	'scyl' scyl . ,
	'ecyl' ecyl . ,
	'mode' mode . ,
	'requesters' requesters . ,
	'recalibratecheck' recalibratecheck . ,
	'smartrefresh' smartrefresh . ,
	'dest' dest . ,
	'source' source . ,
	1 qm .

if qm = '?' then do
	say 'source/K/A,dest/K/A,mode/K,verify/K,date/K,comp/K,printerrors/K,incname/K,ffs/K,intl/K,dircache/K,talk/K,auto/K,label/K,filename/K,xpklib/K,vdname/K,vdunit/K/N,retry/K/N,scyl/K/N,ecyl/K/N,requesters/K,recalibratecheck/K,smartrefresh/K'
	exit 0
end



/*
address command 'run >NIL: <NIL: SD NoGUI'

address command 'WaitForPort SUPERDUPER'

address SUPERDUPER

*/

say verify
say date
say comp
say printerrors
say incname
say ffs
say intl
say dircache
say talk
say auto
say label
say filename
say xpklib
say vdname
say vdunit
say retry
say scyl
say ecyl
say mode
say requesters
say recalibratecheck
say smartrefresh
say dest
say source
