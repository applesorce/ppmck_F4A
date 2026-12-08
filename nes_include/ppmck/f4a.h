;-------------------------------------------------------------------------------
; F4A (Famicom 4bit ADPCM) channel driver for ppmck
;
; Behaviour follows FMP v4's ADPCM part (see doc/FMP4_ADPCM_FINDINGS.md):
;   key on  : RESET, pan, start, end, Delta-N, level, START (no REPEAT)
;   gate end: RESET (the compiler emits a rest ($fc) only for a gate (q) end)
;   note end / rest: nothing (the compiler emits wait ($f4)), the sample plays to its end
; Pitch is multiplicative: Delta-N = (Delta-N of the sample) * 2^((octave-5) + note/12)
; (o5 = the original speed).
;
; Per channel memory used (all indexed by channel_selx2):
;   register_high = sample number (@n)
;   register_low  = volume (0..15, v command)
;   detune_dat    = pan set by the P command (0 = not set, use the sample's pan)
; Zero page: ind_lda_add = sample info pointer, t0..t3 / drvtmp0..3 = calculation
; The sample info table (f4a_info, 8 bytes per sample) is written into effect.h:
;   +0 start u16, +2 end u16, +4 Delta-N u16, +6 reserved, +7 pan (bit7 L, bit6 R)
;-------------------------------------------------------------------------------

F4A_CTRL	=	$41E0
F4A_PAN		=	$41E1
F4A_START_L	=	$41E2
F4A_START_H	=	$41E3
F4A_END_L	=	$41E4
F4A_END_H	=	$41E5
F4A_DELTA_L	=	$41E9
F4A_DELTA_H	=	$41EA
F4A_LEVEL	=	$41EB

F4A_OCTAVE_BASE	=	5		;o5 = original speed

f4a_sound_init:
	lda	#$0f			;default volume = max
	sta	register_low+PTRF4A*2
	rts

;-------------------------------------------------------------------------------
sound_f4a:
	ldx	<channel_selx2
	dec	sound_counter,x		;counter - 1
	bne	.end
	jsr	sound_f4a_read
	ldx	<channel_selx2
	lda	rest_flag,x
	and	#%00000010		;key on flag
	beq	.end
	jsr	sound_f4a_write
	ldx	<channel_selx2
	lda	rest_flag,x
	and	#%11111101		;key on flag off
	sta	rest_flag,x
.end:
	rts

;-------------------------------------------------------------------------------
sound_f4a_read:
	ldx	<channel_selx2

	lda	sound_bank,x
	jsr	change_bank

	lda	[sound_add_low,x]
;----------
;repeat end
	cmp	#$a0
	bne	.loop2
	jsr	loop_sub
	jmp	sound_f4a_read
;----------
;repeat escape
.loop2:
	cmp	#$a1
	bne	.bank
	jsr	loop_sub2
	jmp	sound_f4a_read
;----------
;bank / goto
.bank:
	cmp	#$ee
	bne	.voice
	jsr	data_bank_addr
	jmp	sound_f4a_read
;----------
;sample select (@n)
.voice:
	cmp	#$fe
	bne	.volume
	jsr	sound_data_address
	lda	[sound_add_low,x]
	and	#$7f
	sta	register_high,x
	jsr	sound_data_address
	jmp	sound_f4a_read
;----------
;volume (v)
.volume:
	cmp	#$fd
	bne	.rest
	jsr	sound_data_address
	lda	[sound_add_low,x]
	and	#$0f
	sta	register_low,x
	jsr	sound_data_address
	jmp	sound_f4a_read
;----------
;rest = gate end of a note -> RESET (stop)
.rest:
	cmp	#$fc
	bne	.pan
	lda	rest_flag,x
	ora	#%00000001
	sta	rest_flag,x
	jsr	sound_data_address
	lda	[sound_add_low,x]
	sta	sound_counter,x
	lda	#$01			;RESET
	sta	F4A_CTRL
	jsr	sound_data_address
	rts
;----------
;pan (P)
.pan:
	cmp	#$e5
	bne	.ycmd
	jsr	sound_data_address
	lda	[sound_add_low,x]
	sta	detune_dat,x
	jsr	sound_data_address
	jmp	sound_f4a_read
;----------
.ycmd:
	cmp	#$f5
	bne	.wait
	jsr	y_sub
	jmp	sound_f4a_read
;----------
;wait (note end / rest: nothing is written)
.wait:
	cmp	#$f4
	bne	.note
	jsr	wait_sub
	rts
;----------
;note
.note:
	sta	sound_sel,x
	jsr	sound_data_address
	lda	[sound_add_low,x]
	sta	sound_counter,x
	jsr	sound_data_address
	jsr	effect_init		;sets the key on flag
	rts

;-------------------------------------------------------------------------------
; key on
sound_f4a_write:
	ldx	<channel_selx2

	lda	#$01			;RESET
	sta	F4A_CTRL

	;ind_lda_add = f4a_info + sample * 8
	lda	#$00
	sta	<t1
	lda	register_high,x
	asl	a
	rol	<t1
	asl	a
	rol	<t1
	asl	a
	rol	<t1
	clc
	adc	#LOW(f4a_info)
	sta	<ind_lda_add
	lda	<t1
	adc	#HIGH(f4a_info)
	sta	<ind_lda_add+1

	;pan: the P command, otherwise the sample's pan
	ldy	#7
	lda	[ind_lda_add],y
	ldy	detune_dat,x
	beq	.pan_sample
	tya
.pan_sample:
	and	#$c0
	sta	F4A_PAN

	;start / end
	ldy	#0
	lda	[ind_lda_add],y
	sta	F4A_START_L
	iny
	lda	[ind_lda_add],y
	sta	F4A_START_H
	iny
	lda	[ind_lda_add],y
	sta	F4A_END_L
	iny
	lda	[ind_lda_add],y
	sta	F4A_END_H

	;multiplier of the note: m = (2^(note/12) - 1) * 65536
	lda	sound_sel,x
	and	#$0f
	cmp	#12
	bcc	.note_ok
	lda	#$00			;not a real note (below o0)
.note_ok:
	asl	a
	tay
	lda	f4a_note_table,y
	sta	<t0
	lda	f4a_note_table+1,y
	sta	<t1

	;octave
	lda	sound_sel,x
	lsr	a
	lsr	a
	lsr	a
	lsr	a
	sta	temporary2

	;d = Delta-N of the sample
	ldy	#4
	lda	[ind_lda_add],y
	sta	<t2
	iny
	lda	[ind_lda_add],y
	sta	<t3

	;p = d * m (32 bit)
	lda	#$00
	sta	<drvtmp0
	sta	<drvtmp1
	sta	<drvtmp2
	sta	<drvtmp3
	ldx	#16
.mul:
	lsr	<t1
	ror	<t0
	bcc	.skip
	clc
	lda	<drvtmp2
	adc	<t2
	sta	<drvtmp2
	lda	<drvtmp3
	adc	<t3
	sta	<drvtmp3
.skip:
	ror	<drvtmp3
	ror	<drvtmp2
	ror	<drvtmp1
	ror	<drvtmp0
	dex
	bne	.mul

	;r = d + (p >> 16)  (17 bit: t0,t1,temporary)
	clc
	lda	<t2
	adc	<drvtmp2
	sta	<t0
	lda	<t3
	adc	<drvtmp3
	sta	<t1
	lda	#$00
	rol	a
	sta	temporary

	;octave shift (o5 = no shift)
	lda	temporary2
	sec
	sbc	#F4A_OCTAVE_BASE
	beq	.out
	bcs	.left
	eor	#$ff			;negative -> count
	clc
	adc	#$01
	tax
.rs:
	lsr	temporary
	ror	<t1
	ror	<t0
	dex
	bne	.rs
	beq	.out			;always
.left:
	tax
.ls:
	asl	<t0
	rol	<t1
	rol	temporary
	bne	.sat
	dex
	bne	.ls
.out:
	lda	temporary
	bne	.sat
.write:
	lda	<t0
	sta	F4A_DELTA_L
	lda	<t1
	sta	F4A_DELTA_H

	;level = volume * 17
	ldx	<channel_selx2
	lda	register_low,x
	and	#$0f
	sta	temporary2
	asl	a
	asl	a
	asl	a
	asl	a
	ora	temporary2
	sta	F4A_LEVEL

	lda	#$80			;START (no REPEAT)
	sta	F4A_CTRL
	rts
.sat:
	lda	#$ff
	sta	<t0
	sta	<t1
	bne	.write			;always

;-------------------------------------------------------------------------------
; (2^(n/12) - 1) * 65536, n = 0..11
f4a_note_table:
	dw	$0000,$0F39,$1F5A,$3070
	dw	$428A,$55B8,$6A0A,$7F91
	dw	$9660,$AE8A,$C824,$E343
