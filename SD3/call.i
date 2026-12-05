LibCall		macro
		jsr	_LVO\1(a6)
		endm

ExCall		macro
		move.l	_SysBase,a6
		jsr	_LVO\1(a6)
		endm

GfxCall		macro
		move.l	_GfxBase,a6
		jsr	_LVO\1(a6)
		endm
