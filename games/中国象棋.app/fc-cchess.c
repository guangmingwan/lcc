void game_reset()
{
	goto Lff02;
Ld019:
	LDA #$00
	STA $008f
	LDA #$00
	STA $0362
	JSR $d5a1
	JSR $c8ad
	JSR $d686
Ld02c:
	JSR $d14f
	LDX $b8
	CPX #$08
	BCS $d04a
	JSR $d7f7
	INC $b8
	LDA $b8
	CMP #$08
	BNE $d02c
	LDA #$00
	STA $b8
	JMP $d02c
Ld04a:
	LDA $c7
	LSR A
	LSR A
	AND $c7
	AND #$03
	BEQ $d068
	JSR $d7f7
	INC $b8
	LDA $b8
	CMP #$20
	BNE $d02c
	LDA #$08
	STA $b8
	JMP $d02c
Ld068:
	JSR $d7bb
	JMP $d019
Lf815:
	SEI
	CLD
	LDA #$10
	STA $2000
	LDX #$ff
	TXS
Lf81f:
	LDA $2002
	BPL $f81f
Lf824:
	LDA $2002
	BPL $f824
	LDY #$07
	STY $01
	LDY #$00
	STY $00
	TYA
Lf832:
	STA ($00),Y
	DEY
	BNE $f832
	DEC $01
	BPL $f832
	STA $01
	LDA #$00
	STA $4011
	LDA #$00
	STA $4015
	LDA #$30
	JSR $f888
	LDA #$06
	JSR $f8a2
	LDA #$ff
	STA $de
	JSR $f8aa
	JSR $f8b8
	JSR $f8c5
	JSR $f90e
	JSR $f119
	JSR $cdbc
	LDA #$0f
	STA $4015
	JSR $f89b
	JSR $f881
	JMP $d019
Lff02:
	LDX #$00
	JSR $ff2c
	JMP $f815
}

void game_nmi()
{
	PHA
	TXA
	PHA
	TYA
	PHA
	PHP
	LDA #$00
	STA $2003
	LDA #$02
	STA $4014
	INC $d0
	BNE $f95f
	INC $d1
Lf95f:
	JSR $fa3f
	JSR $e56c
	LDA $e2
	STA $2000
	JSR $f8aa
	JSR $f9d5
	JSR $d572
	JSR $f985
	JSR $e90b
	PLP
	PLA
	TAY
	PLA
	TAX
	PLA
	JMP $f983
Lf983:
	RTI
}

void sub_8049()
{
	LDX $c0
	LDA $00,X
	BEQ $8070
	TAX
	LDY $c1
	AND $0000,Y
	AND #$30
	BNE $8072
	TYA
	SEC
	SBC $c0
	TAY
	LDA $81ba,X
	AND $8354,Y
	BNE $8072
	LDA $8110,X
	PHA
	LDA $80f0,X
	PHA
	RTS
L8070:
	LDA #$ff
L8072:
	RTS
}

void sub_8555()
{
	PHA
	TXA
	PHA
	TYA
	PHA
	LDA $c0
	PHA
	LDA $c1
	PHA
	LDA $84,X
	STA $c1
	TXA
	EOR #$30
	TAX
L8568:
	TXA
	PHA
	LDA $84,X
	BMI $857c
	STA $c0
	JSR $8049
	BNE $857c
	PLA
	SEC
	JMP $8585
L857c:
	PLA
	TAX
	INX
	TXA
	AND #$0f
	BNE $8568
	CLC
L8585:
	PLA
	STA $c1
	PLA
	STA $c0
	PLA
	TAY
	PLA
	TAX
	PLA
	RTS
}

void sub_8597()
{
	STA $0580
	LDA #$00
	STA $c6
	STA $cc
	STA $cd
	JSR $8886
	JSR $8701
	LDA $0436
	EOR $0454
	EOR $d015
	EOR $d017
	BNE $85c5
	LDA $0500
	CMP #$02
	BCC $85c5
	AND #$01
	STA $0500
	INC $0500
L85c5:
	LDX $0500
	CPX #$02
	BCS $85df
	DEX
	BMI $85d8
	LDA $0581
	STA $0408
	LDX $0501
L85d8:
	STX $0400
	JMP $8690
L85df:
	LDX #$07
	LDA #$ff
	STA $0400
L85e6:
	STA $0490,X
	STA $0498,X
	STA $04a0,X
	STA $04a8,X
	DEX
	BPL $85e6
	LDX #$00
	STX $cf
	LDA $c7
	AND #$10
	BEQ $8607
	LDX #$0f
	LDY #$f1
	JMP $860b
L8607:
	LDX #$f1
	LDY #$0f
L860b:
	STX $06f2
	STY $06f1
	LDX #$00
	STX $0672
	STX $0671
L8619:
	LDA $0672
	PHA
	LDA $06f2
	PHA
	JSR $869c
	PLA
	TAX
	PLA
	CMP $0672
	BNE $8654
	CPX $06f2
	BNE $8654
	LDA $c7
	AND #$10
	BEQ $863f
	LDX #$0f
	LDY #$f1
	JMP $8643
L863f:
	LDX #$f1
	LDY #$0f
L8643:
	STX $06f2
	STY $06f1
	LDX #$00
	STX $0672
	STX $0671
	JSR $869c
L8654:
	INC $cf
	LDA $cf
	CMP $0580
	BCS $8690
	LDA $c7
	AND #$10
	BEQ $8678
	LDA $0772
	SEC
	SBC #$32
	STA $0672
	LDA $07f2
	SBC #$00
	STA $06f2
	JMP $8619
L8678:
	LDA $0772
	CLC
	ADC #$32
	STA $0672
	LDA $07f2
	ADC #$00
	STA $06f2
	JMP $8619
L8690:
	LDA $0400
	STA $c0
	LDA $0408
	STA $c1
	RTS
}

void sub_869c()
{
	LDA #$ff
	STA $05f2
	LDX #$10
	LDA $c7
	AND #$10
	BNE $86ab
	LDX #$f0
L86ab:
	STX $07f2
	LDA #$00
	STA $0772
	STA $ce
	LDA #$ff
	STA $0480
	LDA $0400
	BMI $86d7
	STA $c0
	LDA $0408
	STA $c1
	LDA #$01
	STA $ce
	JSR $86f3
	LDA $c0
	STA $0480
	LDA $c1
	STA $0488
L86d7:
	LDX #$00
L86d9:
	LDA $0501,X
	STA $c0
	LDA $0581,X
	STA $c1
	TXA
	PHA
	JSR $86f3
	PLA
	TAX
	INX
	CPX $0500
	BCC $86d9
	RTS
}

void sub_86f3()
{
	LDA $c7
	AND #$10
	BEQ $86fd
	JMP $b1fb
L86fd:
	JMP $b583
Lb18c:
	LDA $c1
	PHA
	LDA $04b1,X
	LDY $04c1,X
	TAX
	LDA $0000,Y
	STA $00,X
	LDA #$00
	STA $0000,Y
	STX $c1
	JSR $8049
	BEQ $b1c0
	LDX $c6
	LDA $04b1,X
	LDY $04c1,X
	TAX
	LDA $00,X
	STA $0000,Y
	LDA #$00
	STA $00,X
	PLA
	STA $c1
	JMP $b281
Lb1c0:
	LDX $c6
	LDA $04b1,X
	LDY $04c1,X
	TAX
	LDA $00,X
	STA $0000,Y
	LDA #$00
	STA $00,X
	PLA
	STA $c1
	RTS
Lb1fb:
	LDX $c6
	LDA $04c0,X
	CMP $c0
	BNE $b281
	LDA $04b0,X
	CMP $c1
	BNE $b281
	LDA $04d0,X
	BNE $b281
	LDA $04d1,X
	BNE $b281
	LDY $04c1,X
	LDA $0000,Y
	TAY
	LDA $81ba,Y
	AND #$c8
	BNE $b22b
	LDA $06f2,X
	BMI $b25a
	JMP $b18c
Lb22b:
	AND #$80
	BNE $b242
	SEC
	LDA $04c1,X
	SBC $04b1,X
	CMP #$01
	BEQ $b281
Lb23a:
	LDA $06f2,X
	BMI $b25a
	JMP $b18c
Lb242:
	SEC
	LDA $04b1,X
	SBC $04c1,X
	TAY
	LDA $8454,Y
	CLC
	ADC $04c1,X
	TAY
	LDA $0000,Y
	BEQ $b23a
	JMP $b281
Lb25a:
	RTS
Lb281:
	CPX #$07
	BCS $b298
	LDA $0480,X
	BMI $b298
	CMP $c0
	BNE $b29c
	LDA $0488,X
	CMP $c1
	BNE $b29c
	RTS
Lb298:
	JMP $b392
Lb29c:
	SEC
	LDA $0772,X
	SBC $0672,X
	LDA $07f2,X
	SBC $06f2,X
	BCC $b298
	LDA $0672,X
	CLC
	ADC #$01
	STA $0673,X
	LDA $06f2,X
	ADC #$00
	STA $06f3,X
	LDX $c6
	LDA $c8
	STA $04e2,X
	LDA $c9
	STA $04f2,X
	LDA $c0
	STA $04b2,X
	LDA $c1
	STA $04c2,X
	TAY
	LDA $0000,Y
	STA $04d2,X
	BEQ $b2fd
	TAX
	LDA #$ff
	STA $84,X
	LDA $88bf,X
	STA $ca
	LDA $88df,X
	STA $cb
	LDA $c8
	CLC
	ADC ($ca),Y
	BCC $b2f3
	INC $c9
Lb2f3:
	STA $c8
	LDA $c9
	CLC
	ADC $88ff,X
	STA $c9
Lb2fd:
	LDX $c0
	LDA $00,X
	STA $0000,Y
	TAX
	STY $84,X
	LDA $88bf,X
	STA $ca
	LDA $88df,X
	STA $cb
	LDA $c8
	CLC
	ADC ($ca),Y
	BCC $b31a
	INC $c9
Lb31a:
	LDY $c0
	LDX #$00
	STX $00,Y
	SEC
	SBC ($ca),Y
	BCS $b327
	DEC $c9
Lb327:
	STA $c8
	LDX $c6
	LDA $05f2,X
	CMP #$f0
	BPL $b348
	LDA $04c1,X
	CMP $c1
	BEQ $b348
	STA $c0
	LDA $a4
	BMI $b348
	LDA $94
	STA $c1
	JSR $8049
	BEQ $b36a
Lb348:
	INC $c6
	LDA $cf
	PHA
	JSR $a211
	PLA
	STA $cf
	DEC $c6
	LDX $c6
	SEC
	LDA $0672,X
	SBC $0773,X
	LDA $06f2,X
	SBC $07f3,X
	BCS $b36a
	JMP $b424
Lb36a:
	LDX $c6
	LDA $04e2,X
	STA $c8
	LDA $04f2,X
	STA $c9
	LDA $04b2,X
	STA $c0
	LDY $04c2,X
	STY $c1
	LDA $04d2,X
	TAX
	STY $84,X
	LDX $00,Y
	STA $0000,Y
	LDY $c0
	STY $84,X
	STX $00,Y
	RTS
Lb392:
	LDX $c6
	LDA $c8
	STA $04e2,X
	LDA $c9
	STA $04f2,X
	LDA $c0
	STA $04b2,X
	LDA $c1
	STA $04c2,X
	TAY
	LDA $0000,Y
	STA $04d2,X
	BEQ $b3d3
	TAX
	LDA #$ff
	STA $84,X
	LDA $88bf,X
	STA $ca
	LDA $88df,X
	STA $cb
	LDA $c8
	CLC
	ADC ($ca),Y
	BCC $b3c9
	INC $c9
Lb3c9:
	STA $c8
	LDA $c9
	CLC
	ADC $88ff,X
	STA $c9
Lb3d3:
	LDX $c0
	LDA $00,X
	STA $0000,Y
	TAX
	STY $84,X
	LDA $88bf,X
	STA $ca
	LDA $88df,X
	STA $cb
	LDA $c8
	CLC
	ADC ($ca),Y
	BCC $b3f0
	INC $c9
Lb3f0:
	LDY $c0
	LDX #$00
	STX $00,Y
	SEC
	SBC ($ca),Y
	BCS $b3fd
	DEC $c9
Lb3fd:
	STA $c8
	LDX $c6
	LDA $05f2,X
	CMP #$f0
	BPL $b424
	LDA $04c1,X
	CMP $c1
	BEQ $b424
	STA $c0
	LDA $a4
	BMI $b424
	LDA $94
	STA $c1
	JSR $8049
	BNE $b422
	JMP $b36a
Lb422:
	LDX $c6
Lb424:
	LDA $0671,X
	STA $0673,X
	LDA $06f1,X
	STA $06f3,X
	INC $c6
	LDA $cf
	PHA
	JSR $a211
	PLA
	STA $cf
	DEC $c6
	LDX $c6
	LDA $04e2,X
	STA $c8
	LDA $04f2,X
	STA $c9
	LDA $04b2,X
	STA $c0
	LDY $04c2,X
	STY $c1
	LDA $04d2,X
	TAX
	STY $84,X
	LDX $00,Y
	STA $0000,Y
	LDY $c0
	STY $84,X
	STX $00,Y
	LDX $c6
	SEC
	LDA $0772,X
	SBC $0773,X
	LDA $07f2,X
	SBC $07f3,X
	BCC $b477
	RTS
Lb477:
	LDA $0773,X
	STA $0772,X
	LDA $07f3,X
	STA $07f2,X
	CPX #$07
	BCS $b4a7
	LDY $b174,X
	LDA $c0
	STA $0400,Y
	LDA $c1
	STA $0408,Y
	JMP $b49f
Lb498:
	LDA $0418,Y
	STA $0409,Y
	INY
Lb49f:
	LDA $0410,Y
	STA $0401,Y
	BPL $b498
Lb4a7:
	SEC
	LDA $0672,X
	SBC $0772,X
	LDA $06f2,X
	SBC $07f2,X
	BCC $b4b8
	RTS
Lb4b8:
	SEC
	LDA $0772,X
	SBC $0671,X
	LDA $07f2,X
	SBC $06f1,X
	BCS $b4d5
	LDA $0772,X
	STA $0672,X
	LDA $07f2,X
	STA $06f2,X
	RTS
Lb4d5:
	CPX #$08
	BCS $b50d
	LDA $05f2,X
	BMI $b50d
	BEQ $b4f7
	LDA $0490,X
	BMI $b503
	LDA $c0
	STA $04a0,X
	LDA $c1
	STA $04a8,X
	LDA $0572,X
	TAX
	TXS
	RTS
Lb4f7:
	LDA $0490,X
	STA $04a0,X
	LDA $0498,X
	STA $04a8,X
Lb503:
	LDA $c0
	STA $0490,X
	LDA $c1
	STA $0498,X
Lb50d:
	LDA $0572,X
	TAX
	TXS
	RTS
Lb514:
	LDA $c1
	PHA
	LDA $04b1,X
	LDY $04c1,X
	TAX
	LDA $0000,Y
	STA $00,X
	LDA #$00
	STA $0000,Y
	STX $c1
	JSR $8049
	BEQ $b548
	LDX $c6
	LDA $04b1,X
	LDY $04c1,X
	TAX
	LDA $00,X
	STA $0000,Y
	LDA #$00
	STA $00,X
	PLA
	STA $c1
	JMP $b609
Lb548:
	LDX $c6
	LDA $04b1,X
	LDY $04c1,X
	TAX
	LDA $00,X
	STA $0000,Y
	LDA #$00
	STA $00,X
	PLA
	STA $c1
	RTS
Lb583:
	LDX $c6
	LDA $04c0,X
	CMP $c0
	BNE $b609
	LDA $04b0,X
	CMP $c1
	BNE $b609
	LDA $04d0,X
	BNE $b609
	LDA $04d1,X
	BNE $b609
	LDY $04c1,X
	LDA $0000,Y
	TAY
	LDA $81ba,Y
	AND #$c8
	BNE $b5b3
	LDA $06f2,X
	BPL $b5e2
	JMP $b514
Lb5b3:
	AND #$80
	BNE $b5ca
	SEC
	LDA $04c1,X
	SBC $04b1,X
	CMP #$ff
	BEQ $b609
Lb5c2:
	LDA $06f2,X
	BPL $b5e2
	JMP $b514
Lb5ca:
	SEC
	LDA $04b1,X
	SBC $04c1,X
	TAY
	LDA $8454,Y
	CLC
	ADC $04c1,X
	TAY
	LDA $0000,Y
	BEQ $b5c2
	JMP $b609
Lb5e2:
	RTS
Lb609:
	CPX #$07
	BCS $b620
	LDA $0480,X
	BMI $b620
	CMP $c0
	BNE $b624
	LDA $0488,X
	CMP $c1
	BNE $b624
	RTS
Lb620:
	JMP $b71a
Lb624:
	SEC
	LDA $0672,X
	SBC $0772,X
	LDA $06f2,X
	SBC $07f2,X
	BCC $b620
	LDA $0672,X
	SEC
	SBC #$01
	STA $0673,X
	LDA $06f2,X
	SBC #$00
	STA $06f3,X
	LDX $c6
	LDA $c8
	STA $04e2,X
	LDA $c9
	STA $04f2,X
	LDA $c0
	STA $04b2,X
	LDA $c1
	STA $04c2,X
	TAY
	LDA $0000,Y
	STA $04d2,X
	BEQ $b685
	TAX
	LDA #$ff
	STA $84,X
	LDA $88bf,X
	STA $ca
	LDA $88df,X
	STA $cb
	LDA $c8
	SEC
	SBC ($ca),Y
	BCS $b67b
	DEC $c9
Lb67b:
	STA $c8
	LDA $c9
	SEC
	SBC $88ff,X
	STA $c9
Lb685:
	LDX $c0
	LDA $00,X
	STA $0000,Y
	TAX
	STY $84,X
	LDA $88bf,X
	STA $ca
	LDA $88df,X
	STA $cb
	LDA $c8
	SEC
	SBC ($ca),Y
	BCS $b6a2
	DEC $c9
Lb6a2:
	LDY $c0
	LDX #$00
	STX $00,Y
	CLC
	ADC ($ca),Y
	BCC $b6af
	INC $c9
Lb6af:
	STA $c8
	LDX $c6
	LDA $05f2,X
	CMP #$f0
	BPL $b6d0
	LDA $04c1,X
	CMP $c1
	BEQ $b6d0
	STA $c0
	LDA $94
	BMI $b6d0
	LDA $a4
	STA $c1
	JSR $8049
	BEQ $b6f2
Lb6d0:
	INC $c6
	LDA $cf
	PHA
	JSR $92af
	PLA
	STA $cf
	DEC $c6
	LDX $c6
	SEC
	LDA $0773,X
	SBC $0672,X
	LDA $07f3,X
	SBC $06f2,X
	BCS $b6f2
	JMP $b7ac
Lb6f2:
	LDX $c6
	LDA $04e2,X
	STA $c8
	LDA $04f2,X
	STA $c9
	LDA $04b2,X
	STA $c0
	LDY $04c2,X
	STY $c1
	LDA $04d2,X
	TAX
	STY $84,X
	LDX $00,Y
	STA $0000,Y
	LDY $c0
	STY $84,X
	STX $00,Y
	RTS
Lb71a:
	LDX $c6
	LDA $c8
	STA $04e2,X
	LDA $c9
	STA $04f2,X
	LDA $c0
	STA $04b2,X
	LDA $c1
	STA $04c2,X
	TAY
	LDA $0000,Y
	STA $04d2,X
	BEQ $b75b
	TAX
	LDA #$ff
	STA $84,X
	LDA $88bf,X
	STA $ca
	LDA $88df,X
	STA $cb
	LDA $c8
	SEC
	SBC ($ca),Y
	BCS $b751
	DEC $c9
Lb751:
	STA $c8
	LDA $c9
	SEC
	SBC $88ff,X
	STA $c9
Lb75b:
	LDX $c0
	LDA $00,X
	STA $0000,Y
	TAX
	STY $84,X
	LDA $88bf,X
	STA $ca
	LDA $88df,X
	STA $cb
	LDA $c8
	SEC
	SBC ($ca),Y
	BCS $b778
	DEC $c9
Lb778:
	LDY $c0
	LDX #$00
	STX $00,Y
	CLC
	ADC ($ca),Y
	BCC $b785
	INC $c9
Lb785:
	STA $c8
	LDX $c6
	LDA $05f2,X
	CMP #$f0
	BPL $b7ac
	LDA $04c1,X
	CMP $c1
	BEQ $b7ac
	STA $c0
	LDA $94
	BMI $b7ac
	LDA $a4
	STA $c1
	JSR $8049
	BNE $b7aa
	JMP $b6f2
Lb7aa:
	LDX $c6
Lb7ac:
	LDA $0671,X
	STA $0673,X
	LDA $06f1,X
	STA $06f3,X
	INC $c6
	LDA $cf
	PHA
	JSR $92af
	PLA
	STA $cf
	DEC $c6
	LDX $c6
	LDA $04e2,X
	STA $c8
	LDA $04f2,X
	STA $c9
	LDA $04b2,X
	STA $c0
	LDY $04c2,X
	STY $c1
	LDA $04d2,X
	TAX
	STY $84,X
	LDX $00,Y
	STA $0000,Y
	LDY $c0
	STY $84,X
	STX $00,Y
	LDX $c6
	SEC
	LDA $0773,X
	SBC $0772,X
	LDA $07f3,X
	SBC $07f2,X
	BCC $b7ff
	RTS
Lb7ff:
	LDA $0773,X
	STA $0772,X
	LDA $07f3,X
	STA $07f2,X
	CPX #$07
	BCS $b82f
	LDY $b174,X
	LDA $c0
	STA $0400,Y
	LDA $c1
	STA $0408,Y
	JMP $b827
Lb820:
	LDA $0418,Y
	STA $0409,Y
	INY
Lb827:
	LDA $0410,Y
	STA $0401,Y
	BPL $b820
Lb82f:
	SEC
	LDA $0772,X
	SBC $0672,X
	LDA $07f2,X
	SBC $06f2,X
	BCC $b840
	RTS
Lb840:
	SEC
	LDA $0671,X
	SBC $0772,X
	LDA $06f1,X
	SBC $07f2,X
	BCS $b85d
	LDA $0772,X
	STA $0672,X
	LDA $07f2,X
	STA $06f2,X
	RTS
Lb85d:
	CPX #$08
	BCS $b895
	LDA $05f2,X
	BMI $b895
	BEQ $b87f
	LDA $0490,X
	BMI $b88b
	LDA $c0
	STA $04a0,X
	LDA $c1
	STA $04a8,X
	LDA $0572,X
	TAX
	TXS
	RTS
Lb87f:
	LDA $0490,X
	STA $04a0,X
	LDA $0498,X
	STA $04a8,X
Lb88b:
	LDA $c0
	STA $0490,X
	LDA $c1
	STA $0498,X
Lb895:
	LDA $0572,X
	TAX
	TXS
	RTS
}

void sub_8701()
{
	LDA #$00
	STA $0500
	LDA $c7
	AND #$30
	TAX
	EOR #$30
	TAY
	LDA $84,X
	BPL $8714
	RTS
L8714:
	LDA $0084,Y
	STA $c1
L8719:
	TXA
	PHA
	LDA $84,X
	BMI $872b
	STA $c0
	JSR $8049
	BNE $872b
	PLA
	JMP $87ce
L872b:
	PLA
	TAX
	INX
	TXA
	AND #$0f
	BNE $8719
	LDA $c7
	AND #$30
	TAX
L8738:
	TXA
	PHA
	LDA $84,X
	BMI $8784
	STA $c0
	STA $c1
	LDY $87cf,X
L8745:
	TYA
	PHA
	LDA $87ff,Y
	BEQ $8783
	CLC
	ADC $c1
	STA $c1
	TAX
	LDA $00,X
	BMI $8777
	JSR $878e
	BNE $8769
	JSR $87ce
	LDA $0500
	CMP #$50
	BCC $8769
	PLA
	PLA
	RTS
L8769:
	PLA
	TAY
	PLA
	TAX
	PHA
	LDA $81ba,X
	AND #$06
	BNE $8745
	TYA
	PHA
L8777:
	LDA $c0
	STA $c1
	PLA
	TAY
	INY
	JMP $8745
L8783:
	PLA
L8784:
	PLA
	TAX
	INX
	TXA
	AND #$0f
	BNE $8738
	RTS
L87ce:
	LDX $0500
	LDA $c0
	STA $0501,X
	LDA $c1
	STA $0581,X
	INC $0500
	RTS
}

void sub_878e()
{
	JSR $8049
	BNE $87cb
	LDA $c7
	JSR $b89c
	LDA $c7
	AND #$30
	TAY
	EOR #$30
	TAX
	LDA $0084,Y
	STA $c1
L87a5:
	LDA $84,X
	BMI $87be
	STA $c0
	TXA
	PHA
	JSR $8049
	BNE $87bc
	PLA
	LDA $c7
	JSR $b97e
	LDA #$ff
	RTS
L87bc:
	PLA
	TAX
L87be:
	INX
	TXA
	AND #$0f
	BNE $87a5
	LDA $c7
	JSR $b97e
	LDA #$00
L87cb:
	RTS
}

void sub_87ce()
{
	LDX $0500
	LDA $c0
	STA $0501,X
	LDA $c1
	STA $0581,X
	INC $0500
	RTS
}

void sub_8886()
{
	LDA #$00
	STA $c8
	LDA #$80
	STA $c9
	LDX #$10
L8890:
	LDY $84,X
	BMI $88a9
	LDA $88bf,X
	STA $ca
	LDA $88df,X
	STA $cb
	LDA $c8
	CLC
	ADC ($ca),Y
	STA $c8
	BCC $88a9
	INC $c9
L88a9:
	INX
	CPX #$20
	BNE $8890
	LDX #$20
L88b0:
	LDY $84,X
	BMI $88c9
	LDA $88bf,X
	STA $ca
	LDA $88df,X
	STA $cb
	LDA $c8
	SEC
	SBC ($ca),Y
	STA $c8
	BCS $88c9
	DEC $c9
L88c9:
	INX
	CPX #$30
	BNE $88b0
	RTS
}

void sub_8920()
{
	BRK
	BRK
	BRK
	BRK
	BRK
	BRK
	BRK
	BRK
	BRK
	BRK
	BRK
	BRK
	BRK
	BRK
	BRK
	JSR $0909
	ORA $05
	ORA $05
	ORA ($01,X)
	ORA ($01,X)
	ORA ($01,X)
	ORA ($01,X)
	ORA ($20,X)
	ORA #$09
	ORA $05
	ORA $05
	ORA ($01,X)
	ORA ($01,X)
	ORA ($01,X)
	ORA ($01,X)
	ORA ($8f,X)
	XXX $173f,X
	XXX $ef,X
	XXX $6767
	XXX $67
	XXX $8f8f
	XXX $fb8f
	XXX #$ab
	XXX ($83,X)
	XXX $d35b,Y
	XXX ($d3),Y
	XXX ($fb),Y
	XXX $fbfb,Y
	XXX $8b89,Y
	XXX #$8c
	STY $8c8c
	TXA
	TXA
	TXA
	TXA
	XXX #$89
	XXX #$89
	XXX #$89
	XXX #$8b
	STY $8d8c
	STA $8a8a
	TXA
	TXA
	XXX #$89
	XXX #$89
	XXX #$00
	BRK
	BRK
	XXX $05
	XXX $14,X
	XXX Error!
}

void sub_8dc7()
{
	STX $c1
	LDA $a3
	BMI $8de9
	STA $c0
	LDA $814f
	AND $8160,X
	BNE $8de9
	TXA
	SEC
	SBC $c0
	TAY
	LDA $81d9
	AND $8254,Y
	BNE $8de9
	JSR $b25b
	LDX $c1
L8de9:
	LDA $a2
	BMI $8e09
	STA $c0
	LDA $814e
	AND $8160,X
	BNE $8e09
	TXA
	SEC
	SBC $c0
	TAY
	LDA $81d8
	AND $8254,Y
	BNE $8e09
	JSR $b25b
	LDX $c1
L8e09:
	LDA $a1
	BMI $8e29
	STA $c0
	LDA $814d
	AND $8160,X
	BNE $8e29
	TXA
	SEC
	SBC $c0
	TAY
	LDA $81d7
	AND $8254,Y
	BNE $8e29
	JSR $b25b
	LDX $c1
L8e29:
	LDA $a0
	BMI $8e49
	STA $c0
	LDA $814c
	AND $8160,X
	BNE $8e49
	TXA
	SEC
	SBC $c0
	TAY
	LDA $81d6
	AND $8254,Y
	BNE $8e49
	JSR $b25b
	LDX $c1
L8e49:
	LDA $9f
	BMI $8e69
	STA $c0
	LDA $814b
	AND $8160,X
	BNE $8e69
	TXA
	SEC
	SBC $c0
	TAY
	LDA $81d5
	AND $8254,Y
	BNE $8e69
	JSR $b25b
	LDX $c1
L8e69:
	LDA $9e
	BMI $8e95
	STA $c0
	LDA $814a
	AND $8160,X
	BNE $8e95
	TXA
	SEC
	SBC $c0
	TAY
	LDA $81d4
	AND $8254,Y
	BNE $8e95
	LDA $8454,Y
	CLC
	ADC $c0
	TAY
	LDA $0000,Y
	BNE $8e95
	JSR $b25b
	LDX $c1
L8e95:
	LDA $9d
	BMI $8ec1
	STA $c0
	LDA $8149
	AND $8160,X
	BNE $8ec1
	TXA
	SEC
	SBC $c0
	TAY
	LDA $81d3
	AND $8254,Y
	BNE $8ec1
	LDA $8454,Y
	CLC
	ADC $c0
	TAY
	LDA $0000,Y
	BNE $8ec1
	JSR $b25b
	LDX $c1
L8ec1:
	LDA $9c
	BMI $8ee1
	STA $c0
	LDA $8148
	AND $8160,X
	BNE $8ee1
	TXA
	SEC
	SBC $c0
	TAY
	LDA $81d2
	AND $8254,Y
	BNE $8ee1
	JSR $b25b
	LDX $c1
L8ee1:
	LDA $9b
	BMI $8f01
	STA $c0
	LDA $8147
	AND $8160,X
	BNE $8f01
	TXA
	SEC
	SBC $c0
	TAY
	LDA $81d1
	AND $8254,Y
	BNE $8f01
	JSR $b25b
	LDX $c1
L8f01:
	LDA $9a
	BMI $8f25
	STA $c0
	TXA
	SEC
	SBC $c0
	TAY
	LDA $81d0
	AND $8254,Y
	BNE $8f25
	LDA $8454,Y
	CLC
	ADC $c0
	TAY
	LDA $0000,Y
	BNE $8f25
	JSR $b25b
	LDX $c1
L8f25:
	LDA $99
	BMI $8f49
	STA $c0
	TXA
	SEC
	SBC $c0
	TAY
	LDA $81cf
	AND $8254,Y
	BNE $8f49
	LDA $8454,Y
	CLC
	ADC $c0
	TAY
	LDA $0000,Y
	BNE $8f49
	JSR $b25b
	LDX $c1
L8f49:
	LDA $98
	BMI $8f78
	STA $c0
	SEC
	SBC $c1
	TAY
	LDA $81ce
	AND $8254,Y
	BNE $8f78
L8f5b:
	TXA
	CLC
	ADC $8454,Y
	TAX
	LDA $00,X
	BEQ $8f5b
L8f65:
	TXA
	CLC
	ADC $8454,Y
	TAX
	LDA $00,X
	BEQ $8f65
	CPX $c0
	BNE $8f76
	JSR $b25b
L8f76:
	LDX $c1
L8f78:
	LDA $97
	BMI $8fa7
	STA $c0
	SEC
	SBC $c1
	TAY
	LDA $81cd
	AND $8254,Y
	BNE $8fa7
L8f8a:
	TXA
	CLC
	ADC $8454,Y
	TAX
	LDA $00,X
	BEQ $8f8a
L8f94:
	TXA
	CLC
	ADC $8454,Y
	TAX
	LDA $00,X
	BEQ $8f94
	CPX $c0
	BNE $8fa5
	JSR $b25b
L8fa5:
	LDX $c1
L8fa7:
	LDA $96
	BMI $8fcc
	STA $c0
	SEC
	SBC $c1
	TAY
	LDA $81cc
	AND $8254,Y
	BNE $8fcc
L8fb9:
	TXA
	CLC
	ADC $8454,Y
	TAX
	LDA $00,X
	BEQ $8fb9
	CPX $c0
	BNE $8fca
	JSR $b25b
L8fca:
	LDX $c1
L8fcc:
	LDA $95
	BMI $8ff1
	STA $c0
	SEC
	SBC $c1
	TAY
	LDA $81cb
	AND $8254,Y
	BNE $8ff1
L8fde:
	TXA
	CLC
	ADC $8454,Y
	TAX
	LDA $00,X
	BEQ $8fde
	CPX $c0
	BNE $8fef
	JSR $b25b
L8fef:
	LDX $c1
L8ff1:
	LDA $94
	BMI $9038
	STA $c0
	LDA $00,X
	AND #$0f
	BNE $901e
	TXA
	SEC
	SBC $c0
	TAY
	LDA $81ca
	AND $8254,Y
	BNE $9038
L900a:
	TXA
	SEC
	SBC $8454,Y
	TAX
	LDA $00,X
	BEQ $900a
	CPX $c0
	BNE $9036
	JSR $b25b
	JMP $9036
L901e:
	LDA $8140
	AND $8160,X
	BNE $9038
	TXA
	SEC
	SBC $c0
	TAY
	LDA $81ca
	AND $8254,Y
	BNE $9038
	JSR $b25b
L9036:
	LDX $c1
L9038:
	RTS
}

void sub_903b()
{
	STX $c1
	LDA $b3
	BMI $905d
	STA $c0
	LDA $815f
	AND $8160,X
	BNE $905d
	TXA
	SEC
	SBC $c0
	TAY
	LDA $81e9
	AND $8254,Y
	BNE $905d
	JSR $b5e3
	LDX $c1
L905d:
	LDA $b2
	BMI $907d
	STA $c0
	LDA $815e
	AND $8160,X
	BNE $907d
	TXA
	SEC
	SBC $c0
	TAY
	LDA $81e8
	AND $8254,Y
	BNE $907d
	JSR $b5e3
	LDX $c1
L907d:
	LDA $b1
	BMI $909d
	STA $c0
	LDA $815d
	AND $8160,X
	BNE $909d
	TXA
	SEC
	SBC $c0
	TAY
	LDA $81e7
	AND $8254,Y
	BNE $909d
	JSR $b5e3
	LDX $c1
L909d:
	LDA $b0
	BMI $90bd
	STA $c0
	LDA $815c
	AND $8160,X
	BNE $90bd
	TXA
	SEC
	SBC $c0
	TAY
	LDA $81e6
	AND $8254,Y
	BNE $90bd
	JSR $b5e3
	LDX $c1
L90bd:
	LDA $af
	BMI $90dd
	STA $c0
	LDA $815b
	AND $8160,X
	BNE $90dd
	TXA
	SEC
	SBC $c0
	TAY
	LDA $81e5
	AND $8254,Y
	BNE $90dd
	JSR $b5e3
	LDX $c1
L90dd:
	LDA $ae
	BMI $9109
	STA $c0
	LDA $815a
	AND $8160,X
	BNE $9109
	TXA
	SEC
	SBC $c0
	TAY
	LDA $81e4
	AND $8254,Y
	BNE $9109
	LDA $8454,Y
	CLC
	ADC $c0
	TAY
	LDA $0000,Y
	BNE $9109
	JSR $b5e3
	LDX $c1
L9109:
	LDA $ad
	BMI $9135
	STA $c0
	LDA $8159
	AND $8160,X
	BNE $9135
	TXA
	SEC
	SBC $c0
	TAY
	LDA $81e3
	AND $8254,Y
	BNE $9135
	LDA $8454,Y
	CLC
	ADC $c0
	TAY
	LDA $0000,Y
	BNE $9135
	JSR $b5e3
	LDX $c1
L9135:
	LDA $ac
	BMI $9155
	STA $c0
	LDA $8158
	AND $8160,X
	BNE $9155
	TXA
	SEC
	SBC $c0
	TAY
	LDA $81e2
	AND $8254,Y
	BNE $9155
	JSR $b5e3
	LDX $c1
L9155:
	LDA $ab
	BMI $9175
	STA $c0
	LDA $8157
	AND $8160,X
	BNE $9175
	TXA
	SEC
	SBC $c0
	TAY
	LDA $81e1
	AND $8254,Y
	BNE $9175
	JSR $b5e3
	LDX $c1
L9175:
	LDA $aa
	BMI $9199
	STA $c0
	TXA
	SEC
	SBC $c0
	TAY
	LDA $81e0
	AND $8254,Y
	BNE $9199
	LDA $8454,Y
	CLC
	ADC $c0
	TAY
	LDA $0000,Y
	BNE $9199
	JSR $b5e3
	LDX $c1
L9199:
	LDA $a9
	BMI $91bd
	STA $c0
	TXA
	SEC
	SBC $c0
	TAY
	LDA $81df
	AND $8254,Y
	BNE $91bd
	LDA $8454,Y
	CLC
	ADC $c0
	TAY
	LDA $0000,Y
	BNE $91bd
	JSR $b5e3
	LDX $c1
L91bd:
	LDA $a8
	BMI $91ec
	STA $c0
	SEC
	SBC $c1
	TAY
	LDA $81de
	AND $8254,Y
	BNE $91ec
L91cf:
	TXA
	CLC
	ADC $8454,Y
	TAX
	LDA $00,X
	BEQ $91cf
L91d9:
	TXA
	CLC
	ADC $8454,Y
	TAX
	LDA $00,X
	BEQ $91d9
	CPX $c0
	BNE $91ea
	JSR $b5e3
L91ea:
	LDX $c1
L91ec:
	LDA $a7
	BMI $921b
	STA $c0
	SEC
	SBC $c1
	TAY
	LDA $81dd
	AND $8254,Y
	BNE $921b
L91fe:
	TXA
	CLC
	ADC $8454,Y
	TAX
	LDA $00,X
	BEQ $91fe
L9208:
	TXA
	CLC
	ADC $8454,Y
	TAX
	LDA $00,X
	BEQ $9208
	CPX $c0
	BNE $9219
	JSR $b5e3
L9219:
	LDX $c1
L921b:
	LDA $a6
	BMI $9240
	STA $c0
	SEC
	SBC $c1
	TAY
	LDA $81dc
	AND $8254,Y
	BNE $9240
L922d:
	TXA
	CLC
	ADC $8454,Y
	TAX
	LDA $00,X
	BEQ $922d
	CPX $c0
	BNE $923e
	JSR $b5e3
L923e:
	LDX $c1
L9240:
	LDA $a5
	BMI $9265
	STA $c0
	SEC
	SBC $c1
	TAY
	LDA $81db
	AND $8254,Y
	BNE $9265
L9252:
	TXA
	CLC
	ADC $8454,Y
	TAX
	LDA $00,X
	BEQ $9252
	CPX $c0
	BNE $9263
	JSR $b5e3
L9263:
	LDX $c1
L9265:
	LDA $a4
	BMI $92ac
	STA $c0
	LDA $00,X
	AND #$0f
	BNE $9292
	TXA
	SEC
	SBC $c0
	TAY
	LDA $81da
	AND $8254,Y
	BNE $92ac
L927e:
	TXA
	SEC
	SBC $8454,Y
	TAX
	LDA $00,X
	BEQ $927e
	CPX $c0
	BNE $92aa
	JSR $b5e3
	JMP $92aa
L9292:
	LDA $8150
	AND $8160,X
	BNE $92ac
	TXA
	SEC
	SBC $c0
	TAY
	LDA $81da
	AND $8254,Y
	BNE $92ac
	JSR $b5e3
L92aa:
	LDX $c1
L92ac:
	RTS
}

void sub_92af()
{
	INC $cc
	BNE $92b5
	INC $cd
L92b5:
	TSX
	TXA
	LDX $c6
	CPX #$0c
	BCC $92c9
L92bd:
	LDA $c8
	STA $0772,X
	LDA $c9
	STA $07f2,X
	RTS
L92c9:
	STA $0572,X
	LDY $b174,X
	BMI $92d6
	LDA #$ff
	STA $0400,Y
L92d6:
	LDA $94
	BPL $92e2
	TXA
	ADC #$20
	STA $07f2,X
	RTS
L92e2:
	LDA #$10
	STA $07f2,X
	LDA #$00
	STA $0772,X
	LDA $04c1,X
	STA $c0
	LDA $94
	STA $c1
	JSR $8049
	BNE $9303
	LDA #$e0
	LDX $c6
	JMP $9339
L9303:
	LDX $c6
	DEC $cf
	BPL $9337
	SEC
	LDA $0672,X
	SBC $c8
	LDA $06f2,X
	SBC $c9
	BCS $932d
	SEC
	LDA $c8
	SBC $0671,X
	LDA $c9
	SBC $06f1,X
	BCS $92bd
	LDA $c8
	STA $0672,X
	LDA $c9
	STA $06f2,X
L932d:
	LDA $c8
	STA $0772,X
	LDA $c9
	STA $07f2,X
L9337:
	LDA #$ff
L9339:
	STA $05f2,X
	CPX #$07
	BCS $936c
	LDA #$ff
	STA $0480,X
	LDA $ce
	BEQ $936c
	LDA $0400,X
	BPL $9356
	LDA #$00
	STA $ce
	JMP $936c
L9356:
	STA $c0
	LDA $0408,X
	STA $c1
	JSR $b27f
	LDX $c6
	LDA $c0
	STA $0480,X
	LDA $c1
	STA $0488,X
L936c:
	LDA $04c1,X
	STA $c1
	LDY #$10
L9373:
	LDA $0084,Y
	BMI $9386
	STA $c0
	TYA
	PHA
	JSR $8049
	BNE $9384
	JSR $b27f
L9384:
	PLA
	TAY
L9386:
	INY
	CPY #$20
	BCC $9373
	LDX $c6
	CPX #$08
	BCS $93fa
	LDY $0490,X
	BMI $93fa
	LDA $0000,Y
	AND #$10
	BEQ $93c3
	STY $c0
	LDY $0498,X
	CPY $c1
	BEQ $93c3
	LDA $0000,Y
	BEQ $93b3
	AND #$10
	BEQ $93b7
	JMP $93c3
L93b3:
	LDA $cf
	BMI $93c3
L93b7:
	STY $c1
	JSR $8049
	BNE $93c1
	JSR $b1fb
L93c1:
	LDX $c6
L93c3:
	INC $05f2,X
	LDY $04a0,X
	BMI $93fa
	LDA $0000,Y
	AND #$10
	BEQ $93fa
	STY $c0
	LDA $04a8,X
	CMP $04c1,X
	BEQ $93fa
	TAY
	LDA $0000,Y
	BEQ $93ea
	AND #$10
	BEQ $93ee
	JMP $93fa
L93ea:
	LDA $cf
	BMI $93fa
L93ee:
	STY $c1
	JSR $8049
	BNE $93f8
	JSR $b1fb
L93f8:
	LDX $c6
L93fa:
	INC $05f2,X
	INC $05f2,X
	LDX $a4
	BMI $9407
	JSR $8dc7
L9407:
	LDX $a5
	BMI $940e
	JSR $8dc7
L940e:
	LDX $a6
	BMI $9415
	JSR $8dc7
L9415:
	LDX $c6
	LDA $cf
	CMP #$fe
	BPL $9450
	LDA $05f2,X
	BMI $9450
	LDA $04c0,X
	CMP $04c1,X
	BEQ $944d
	STA $c0
	LDY #$03
L942e:
	LDA $00a4,Y
	BMI $9448
	CMP $04c1,X
	BEQ $9448
	STA $c1
	TYA
	PHA
	JSR $8049
	BNE $9444
	JSR $b25b
L9444:
	PLA
	TAY
	LDX $c6
L9448:
	INY
	CPY #$10
	BCC $942e
L944d:
	RTS
L9450:
	LDX $a7
	BMI $9457
	JSR $8dc7
L9457:
	LDX $a8
	BMI $945e
	JSR $8dc7
L945e:
	LDX $a9
	BMI $9465
	JSR $8dc7
L9465:
	LDX $aa
	BMI $946c
	JSR $8dc7
L946c:
	LDX $ab
	BMI $9473
	JSR $8dc7
L9473:
	LDX $ac
	BMI $947a
	JSR $8dc7
L947a:
	LDX $ad
	BMI $9481
	JSR $8dc7
L9481:
	LDX $ae
	BMI $9488
	JSR $8dc7
L9488:
	LDX $af
	BMI $948f
	JSR $8dc7
L948f:
	LDX $b0
	BMI $9496
	JSR $8dc7
L9496:
	LDX $b1
	BMI $949d
	JSR $8dc7
L949d:
	LDX $b2
	BMI $94a4
	JSR $8dc7
L94a4:
	LDX $b3
	BMI $94ab
	JSR $8dc7
L94ab:
	LDX $c6
	LDA $cf
	BPL $94b9
	LDA $05f2,X
	BMI $94b9
	RTS
L94b9:
	LDX $94
	BMI $9517
	STX $c0
	LDA $8140
	AND $815f,X
	ORA $ff,X
	BNE $94d5
	LDA #$ff
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
L94d5:
	LDA $8140
	AND $8161,X
	ORA $01,X
	BNE $94eb
	LDA #$01
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
L94eb:
	LDA $8140
	AND $8154,X
	ORA $f4,X
	BNE $9501
	LDA #$f4
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
L9501:
	LDA $8140
	AND $816c,X
	ORA $0c,X
	BNE $9517
	LDA #$0c
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
L9517:
	LDX $95
	BPL $9520
	JMP $974c
L9520:
	STX $c0
	LDA $ff,X
	BEQ $952b
	JMP $95b7
L952b:
	LDA #$ff
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
	LDA $fe,X
	BNE $95b7
	LDA #$fe
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
	LDA $fd,X
	BNE $95b7
	LDA #$fd
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
	LDA $fc,X
	BNE $95b7
	LDA #$fc
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
	LDA $fb,X
	BNE $95b7
	LDA #$fb
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
	LDA $fa,X
	BNE $95b7
	LDA #$fa
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
	LDA $f9,X
	BNE $95b7
	LDA #$f9
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
	LDA $f8,X
	BNE $95b7
	LDA #$f8
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
	LDA $f7,X
	BNE $95b7
	LDA #$f7
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
L95b7:
	LDA $01,X
	BEQ $95c0
	JMP $964c
L95c0:
	LDA #$01
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
	LDA $02,X
	BNE $964c
	LDA #$02
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
	LDA $03,X
	BNE $964c
	LDA #$03
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
	LDA $04,X
	BNE $964c
	LDA #$04
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
	LDA $05,X
	BNE $964c
	LDA #$05
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
	LDA $06,X
	BNE $964c
	LDA #$06
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
	LDA $07,X
	BNE $964c
	LDA #$07
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
	LDA $08,X
	BNE $964c
	LDA #$08
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
	LDA $09,X
	BNE $964c
	LDA #$09
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
L964c:
	LDA $f4,X
	BNE $96cc
	LDA #$f4
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
	LDA $e8,X
	BNE $96cc
	LDA #$e8
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
	LDA $dc,X
	BNE $96cc
	LDA #$dc
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
	LDA $d0,X
	BNE $96cc
	LDA #$d0
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
	LDA $c4,X
	BNE $96cc
	LDA #$c4
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
	LDA $b8,X
	BNE $96cc
	LDA #$b8
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
	LDA $ac,X
	BNE $96cc
	LDA #$ac
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
	LDA $a0,X
	BNE $96cc
	LDA #$a0
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
L96cc:
	LDA $0c,X
	BNE $974c
	LDA #$0c
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
	LDA $18,X
	BNE $974c
	LDA #$18
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
	LDA $24,X
	BNE $974c
	LDA #$24
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
	LDA $30,X
	BNE $974c
	LDA #$30
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
	LDA $3c,X
	BNE $974c
	LDA #$3c
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
	LDA $48,X
	BNE $974c
	LDA #$48
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
	LDA $54,X
	BNE $974c
	LDA #$54
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
	LDA $60,X
	BNE $974c
	LDA #$60
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
L974c:
	LDX $96
	BPL $9755
	JMP $9981
L9755:
	STX $c0
	LDA $ff,X
	BEQ $9760
	JMP $97ec
L9760:
	LDA #$ff
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
	LDA $fe,X
	BNE $97ec
	LDA #$fe
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
	LDA $fd,X
	BNE $97ec
	LDA #$fd
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
	LDA $fc,X
	BNE $97ec
	LDA #$fc
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
	LDA $fb,X
	BNE $97ec
	LDA #$fb
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
	LDA $fa,X
	BNE $97ec
	LDA #$fa
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
	LDA $f9,X
	BNE $97ec
	LDA #$f9
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
	LDA $f8,X
	BNE $97ec
	LDA #$f8
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
	LDA $f7,X
	BNE $97ec
	LDA #$f7
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
L97ec:
	LDA $01,X
	BEQ $97f5
	JMP $9881
L97f5:
	LDA #$01
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
	LDA $02,X
	BNE $9881
	LDA #$02
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
	LDA $03,X
	BNE $9881
	LDA #$03
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
	LDA $04,X
	BNE $9881
	LDA #$04
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
	LDA $05,X
	BNE $9881
	LDA #$05
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
	LDA $06,X
	BNE $9881
	LDA #$06
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
	LDA $07,X
	BNE $9881
	LDA #$07
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
	LDA $08,X
	BNE $9881
	LDA #$08
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
	LDA $09,X
	BNE $9881
	LDA #$09
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
L9881:
	LDA $f4,X
	BNE $9901
	LDA #$f4
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
	LDA $e8,X
	BNE $9901
	LDA #$e8
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
	LDA $dc,X
	BNE $9901
	LDA #$dc
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
	LDA $d0,X
	BNE $9901
	LDA #$d0
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
	LDA $c4,X
	BNE $9901
	LDA #$c4
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
	LDA $b8,X
	BNE $9901
	LDA #$b8
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
	LDA $ac,X
	BNE $9901
	LDA #$ac
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
	LDA $a0,X
	BNE $9901
	LDA #$a0
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
L9901:
	LDA $0c,X
	BNE $9981
	LDA #$0c
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
	LDA $18,X
	BNE $9981
	LDA #$18
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
	LDA $24,X
	BNE $9981
	LDA #$24
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
	LDA $30,X
	BNE $9981
	LDA #$30
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
	LDA $3c,X
	BNE $9981
	LDA #$3c
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
	LDA $48,X
	BNE $9981
	LDA #$48
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
	LDA $54,X
	BNE $9981
	LDA #$54
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
	LDA $60,X
	BNE $9981
	LDA #$60
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
L9981:
	LDX $97
	BPL $998a
	JMP $9bb6
L998a:
	STX $c0
	LDA $ff,X
	BEQ $9995
	JMP $9a21
L9995:
	LDA #$ff
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
	LDA $fe,X
	BNE $9a21
	LDA #$fe
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
	LDA $fd,X
	BNE $9a21
	LDA #$fd
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
	LDA $fc,X
	BNE $9a21
	LDA #$fc
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
	LDA $fb,X
	BNE $9a21
	LDA #$fb
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
	LDA $fa,X
	BNE $9a21
	LDA #$fa
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
	LDA $f9,X
	BNE $9a21
	LDA #$f9
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
	LDA $f8,X
	BNE $9a21
	LDA #$f8
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
	LDA $f7,X
	BNE $9a21
	LDA #$f7
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
L9a21:
	LDA $01,X
	BEQ $9a2a
	JMP $9ab6
L9a2a:
	LDA #$01
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
	LDA $02,X
	BNE $9ab6
	LDA #$02
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
	LDA $03,X
	BNE $9ab6
	LDA #$03
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
	LDA $04,X
	BNE $9ab6
	LDA #$04
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
	LDA $05,X
	BNE $9ab6
	LDA #$05
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
	LDA $06,X
	BNE $9ab6
	LDA #$06
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
	LDA $07,X
	BNE $9ab6
	LDA #$07
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
	LDA $08,X
	BNE $9ab6
	LDA #$08
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
	LDA $09,X
	BNE $9ab6
	LDA #$09
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
L9ab6:
	LDA $f4,X
	BNE $9b36
	LDA #$f4
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
	LDA $e8,X
	BNE $9b36
	LDA #$e8
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
	LDA $dc,X
	BNE $9b36
	LDA #$dc
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
	LDA $d0,X
	BNE $9b36
	LDA #$d0
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
	LDA $c4,X
	BNE $9b36
	LDA #$c4
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
	LDA $b8,X
	BNE $9b36
	LDA #$b8
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
	LDA $ac,X
	BNE $9b36
	LDA #$ac
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
	LDA $a0,X
	BNE $9b36
	LDA #$a0
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
L9b36:
	LDA $0c,X
	BNE $9bb6
	LDA #$0c
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
	LDA $18,X
	BNE $9bb6
	LDA #$18
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
	LDA $24,X
	BNE $9bb6
	LDA #$24
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
	LDA $30,X
	BNE $9bb6
	LDA #$30
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
	LDA $3c,X
	BNE $9bb6
	LDA #$3c
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
	LDA $48,X
	BNE $9bb6
	LDA #$48
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
	LDA $54,X
	BNE $9bb6
	LDA #$54
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
	LDA $60,X
	BNE $9bb6
	LDA #$60
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
L9bb6:
	LDX $98
	BPL $9bbf
	JMP $9deb
L9bbf:
	STX $c0
	LDA $ff,X
	BEQ $9bca
	JMP $9c56
L9bca:
	LDA #$ff
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
	LDA $fe,X
	BNE $9c56
	LDA #$fe
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
	LDA $fd,X
	BNE $9c56
	LDA #$fd
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
	LDA $fc,X
	BNE $9c56
	LDA #$fc
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
	LDA $fb,X
	BNE $9c56
	LDA #$fb
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
	LDA $fa,X
	BNE $9c56
	LDA #$fa
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
	LDA $f9,X
	BNE $9c56
	LDA #$f9
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
	LDA $f8,X
	BNE $9c56
	LDA #$f8
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
	LDA $f7,X
	BNE $9c56
	LDA #$f7
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
L9c56:
	LDA $01,X
	BEQ $9c5f
	JMP $9ceb
L9c5f:
	LDA #$01
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
	LDA $02,X
	BNE $9ceb
	LDA #$02
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
	LDA $03,X
	BNE $9ceb
	LDA #$03
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
	LDA $04,X
	BNE $9ceb
	LDA #$04
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
	LDA $05,X
	BNE $9ceb
	LDA #$05
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
	LDA $06,X
	BNE $9ceb
	LDA #$06
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
	LDA $07,X
	BNE $9ceb
	LDA #$07
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
	LDA $08,X
	BNE $9ceb
	LDA #$08
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
	LDA $09,X
	BNE $9ceb
	LDA #$09
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
L9ceb:
	LDA $f4,X
	BNE $9d6b
	LDA #$f4
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
	LDA $e8,X
	BNE $9d6b
	LDA #$e8
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
	LDA $dc,X
	BNE $9d6b
	LDA #$dc
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
	LDA $d0,X
	BNE $9d6b
	LDA #$d0
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
	LDA $c4,X
	BNE $9d6b
	LDA #$c4
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
	LDA $b8,X
	BNE $9d6b
	LDA #$b8
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
	LDA $ac,X
	BNE $9d6b
	LDA #$ac
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
	LDA $a0,X
	BNE $9d6b
	LDA #$a0
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
L9d6b:
	LDA $0c,X
	BNE $9deb
	LDA #$0c
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
	LDA $18,X
	BNE $9deb
	LDA #$18
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
	LDA $24,X
	BNE $9deb
	LDA #$24
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
	LDA $30,X
	BNE $9deb
	LDA #$30
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
	LDA $3c,X
	BNE $9deb
	LDA #$3c
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
	LDA $48,X
	BNE $9deb
	LDA #$48
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
	LDA $54,X
	BNE $9deb
	LDA #$54
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
	LDA $60,X
	BNE $9deb
	LDA #$60
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
L9deb:
	LDX $99
	BPL $9df3
	JMP $9e85
L9df3:
	STX $c0
	LDA $ff,X
	BNE $9e19
	ORA $f2,X
	BNE $9e09
	LDA #$f2
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
L9e09:
	LDA $0a,X
	BNE $9e19
	LDA #$0a
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
L9e19:
	LDA $01,X
	BNE $9e3d
	ORA $f6,X
	BNE $9e2d
	LDA #$f6
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
L9e2d:
	LDA $0e,X
	BNE $9e3d
	LDA #$0e
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
L9e3d:
	LDA $f4,X
	BNE $9e61
	ORA $e7,X
	BNE $9e51
	LDA #$e7
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
L9e51:
	LDA $e9,X
	BNE $9e61
	LDA #$e9
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
L9e61:
	LDA $0c,X
	BNE $9e85
	ORA $17,X
	BNE $9e75
	LDA #$17
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
L9e75:
	LDA $19,X
	BNE $9e85
	LDA #$19
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
L9e85:
	LDX $9a
	BPL $9e8d
	JMP $9f1f
L9e8d:
	STX $c0
	LDA $ff,X
	BNE $9eb3
	ORA $f2,X
	BNE $9ea3
	LDA #$f2
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
L9ea3:
	LDA $0a,X
	BNE $9eb3
	LDA #$0a
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
L9eb3:
	LDA $01,X
	BNE $9ed7
	ORA $f6,X
	BNE $9ec7
	LDA #$f6
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
L9ec7:
	LDA $0e,X
	BNE $9ed7
	LDA #$0e
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
L9ed7:
	LDA $f4,X
	BNE $9efb
	ORA $e7,X
	BNE $9eeb
	LDA #$e7
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
L9eeb:
	LDA $e9,X
	BNE $9efb
	LDA #$e9
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
L9efb:
	LDA $0c,X
	BNE $9f1f
	ORA $17,X
	BNE $9f0f
	LDA #$17
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
L9f0f:
	LDA $19,X
	BNE $9f1f
	LDA #$19
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
L9f1f:
	LDX $9b
	BMI $9f7d
	STX $c0
	LDA $8147
	AND $8153,X
	ORA $f3,X
	BNE $9f3b
	LDA #$f3
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
L9f3b:
	LDA $8147
	AND $816b,X
	ORA $0b,X
	BNE $9f51
	LDA #$0b
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
L9f51:
	LDA $8147
	AND $8155,X
	ORA $f5,X
	BNE $9f67
	LDA #$f5
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
L9f67:
	LDA $8147
	AND $816d,X
	ORA $0d,X
	BNE $9f7d
	LDA #$0d
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
L9f7d:
	LDX $9c
	BMI $9fdb
	STX $c0
	LDA $8148
	AND $8153,X
	ORA $f3,X
	BNE $9f99
	LDA #$f3
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
L9f99:
	LDA $8148
	AND $816b,X
	ORA $0b,X
	BNE $9faf
	LDA #$0b
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
L9faf:
	LDA $8148
	AND $8155,X
	ORA $f5,X
	BNE $9fc5
	LDA #$f5
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
L9fc5:
	LDA $8148
	AND $816d,X
	ORA $0d,X
	BNE $9fdb
	LDA #$0d
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
L9fdb:
	LDX $9d
	BMI $a041
	STX $c0
	LDA $8149
	AND $8146,X
	ORA $f3,X
	ORA $e6,X
	BNE $9ff9
	LDA #$e6
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
L9ff9:
	LDA $8149
	AND $8176,X
	ORA $0b,X
	ORA $16,X
	BNE $a011
	LDA #$16
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
La011:
	LDA $8149
	AND $814a,X
	ORA $f5,X
	ORA $ea,X
	BNE $a029
	LDA #$ea
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
La029:
	LDA $8149
	AND $817a,X
	ORA $0d,X
	ORA $1a,X
	BNE $a041
	LDA #$1a
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
La041:
	LDX $9e
	BMI $a0a7
	STX $c0
	LDA $814a
	AND $8146,X
	ORA $f3,X
	ORA $e6,X
	BNE $a05f
	LDA #$e6
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
La05f:
	LDA $814a
	AND $8176,X
	ORA $0b,X
	ORA $16,X
	BNE $a077
	LDA #$16
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
La077:
	LDA $814a
	AND $814a,X
	ORA $f5,X
	ORA $ea,X
	BNE $a08f
	LDA #$ea
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
La08f:
	LDA $814a
	AND $817a,X
	ORA $0d,X
	ORA $1a,X
	BNE $a0a7
	LDA #$1a
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
La0a7:
	LDX $9f
	BMI $a0ef
	STX $c0
	LDA $814b
	AND $8161,X
	ORA $01,X
	BNE $a0c3
	LDA #$01
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
La0c3:
	LDA $814b
	AND $8154,X
	ORA $f4,X
	BNE $a0d9
	LDA #$f4
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
La0d9:
	LDA $814b
	AND $816c,X
	ORA $0c,X
	BNE $a0ef
	LDA #$0c
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
La0ef:
	LDX $a0
	BMI $a137
	STX $c0
	LDA $814c
	AND $8161,X
	ORA $01,X
	BNE $a10b
	LDA #$01
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
La10b:
	LDA $814c
	AND $8154,X
	ORA $f4,X
	BNE $a121
	LDA #$f4
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
La121:
	LDA $814c
	AND $816c,X
	ORA $0c,X
	BNE $a137
	LDA #$0c
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
La137:
	LDX $a1
	BMI $a17f
	STX $c0
	LDA $814d
	AND $8161,X
	ORA $01,X
	BNE $a153
	LDA #$01
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
La153:
	LDA $814d
	AND $8154,X
	ORA $f4,X
	BNE $a169
	LDA #$f4
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
La169:
	LDA $814d
	AND $816c,X
	ORA $0c,X
	BNE $a17f
	LDA #$0c
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
La17f:
	LDX $a2
	BMI $a1c7
	STX $c0
	LDA $814e
	AND $8161,X
	ORA $01,X
	BNE $a19b
	LDA #$01
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
La19b:
	LDA $814e
	AND $8154,X
	ORA $f4,X
	BNE $a1b1
	LDA #$f4
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
La1b1:
	LDA $814e
	AND $816c,X
	ORA $0c,X
	BNE $a1c7
	LDA #$0c
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
La1c7:
	LDX $a3
	BMI $a20f
	STX $c0
	LDA $814f
	AND $8161,X
	ORA $01,X
	BNE $a1e3
	LDA #$01
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
La1e3:
	LDA $814f
	AND $8154,X
	ORA $f4,X
	BNE $a1f9
	LDA #$f4
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
La1f9:
	LDA $814f
	AND $816c,X
	ORA $0c,X
	BNE $a20f
	LDA #$0c
	CLC
	ADC $c0
	STA $c1
	JSR $b1d7
	LDX $c0
La20f:
	RTS
}

void sub_a211()
{
	INC $cc
	BNE $a217
	INC $cd
La217:
	TSX
	TXA
	LDX $c6
	CPX #$0c
	BCC $a22b
La21f:
	LDA $c8
	STA $0772,X
	LDA $c9
	STA $07f2,X
	RTS
La22b:
	STA $0572,X
	LDY $b174,X
	BMI $a238
	LDA #$ff
	STA $0400,Y
La238:
	LDA $a4
	BPL $a245
	LDA #$e0
	SBC $c6
	STA $07f2,X
	RTS
La245:
	LDA #$f0
	STA $07f2,X
	LDA #$00
	STA $0772,X
	LDA $04c1,X
	STA $c0
	LDA $a4
	STA $c1
	JSR $8049
	BNE $a266
	LDA #$e0
	LDX $c6
	JMP $a29c
La266:
	LDX $c6
	DEC $cf
	BPL $a29a
	SEC
	LDA $c8
	SBC $0672,X
	LDA $c9
	SBC $06f2,X
	BCS $a290
	SEC
	LDA $0671,X
	SBC $c8
	LDA $06f1,X
	SBC $c9
	BCS $a21f
	LDA $c8
	STA $0672,X
	LDA $c9
	STA $06f2,X
La290:
	LDA $c8
	STA $0772,X
	LDA $c9
	STA $07f2,X
La29a:
	LDA #$ff
La29c:
	STA $05f2,X
	CPX #$07
	BCS $a2cf
	LDA #$ff
	STA $0480,X
	LDA $ce
	BEQ $a2cf
	LDA $0400,X
	BPL $a2b9
	LDA #$00
	STA $ce
	JMP $a2cf
La2b9:
	STA $c0
	LDA $0408,X
	STA $c1
	JSR $b607
	LDX $c6
	LDA $c0
	STA $0480,X
	LDA $c1
	STA $0488,X
La2cf:
	LDA $04c1,X
	STA $c1
	LDY #$20
La2d6:
	LDA $0084,Y
	BMI $a2e9
	STA $c0
	TYA
	PHA
	JSR $8049
	BNE $a2e7
	JSR $b607
La2e7:
	PLA
	TAY
La2e9:
	INY
	CPY #$30
	BCC $a2d6
	LDX $c6
	CPX #$08
	BCS $a35d
	LDY $0490,X
	BMI $a35d
	LDA $0000,Y
	AND #$20
	BEQ $a326
	STY $c0
	LDY $0498,X
	CPY $c1
	BEQ $a326
	LDA $0000,Y
	BEQ $a316
	AND #$20
	BEQ $a31a
	JMP $a326
La316:
	LDA $cf
	BMI $a326
La31a:
	STY $c1
	JSR $8049
	BNE $a324
	JSR $b583
La324:
	LDX $c6
La326:
	INC $05f2,X
	LDY $04a0,X
	BMI $a35d
	LDA $0000,Y
	AND #$20
	BEQ $a35d
	STY $c0
	LDA $04a8,X
	CMP $04c1,X
	BEQ $a35d
	TAY
	LDA $0000,Y
	BEQ $a34d
	AND #$20
	BEQ $a351
	JMP $a35d
La34d:
	LDA $cf
	BMI $a35d
La351:
	STY $c1
	JSR $8049
	BNE $a35b
	JSR $b583
La35b:
	LDX $c6
La35d:
	INC $05f2,X
	INC $05f2,X
	LDX $94
	BMI $a36a
	JSR $903b
La36a:
	LDX $95
	BMI $a371
	JSR $903b
La371:
	LDX $96
	BMI $a378
	JSR $903b
La378:
	LDX $c6
	LDA $cf
	CMP #$fe
	BPL $a3b3
	LDA $05f2,X
	BMI $a3b3
	LDA $04c0,X
	CMP $04c1,X
	BEQ $a3b0
	STA $c0
	LDY #$03
La391:
	LDA $0094,Y
	BMI $a3ab
	CMP $04c1,X
	BEQ $a3ab
	STA $c1
	TYA
	PHA
	JSR $8049
	BNE $a3a7
	JSR $b5e3
La3a7:
	PLA
	TAY
	LDX $c6
La3ab:
	INY
	CPY #$10
	BCC $a391
La3b0:
	RTS
La3b3:
	LDX $97
	BMI $a3ba
	JSR $903b
La3ba:
	LDX $98
	BMI $a3c1
	JSR $903b
La3c1:
	LDX $99
	BMI $a3c8
	JSR $903b
La3c8:
	LDX $9a
	BMI $a3cf
	JSR $903b
La3cf:
	LDX $9b
	BMI $a3d6
	JSR $903b
La3d6:
	LDX $9c
	BMI $a3dd
	JSR $903b
La3dd:
	LDX $9d
	BMI $a3e4
	JSR $903b
La3e4:
	LDX $9e
	BMI $a3eb
	JSR $903b
La3eb:
	LDX $9f
	BMI $a3f2
	JSR $903b
La3f2:
	LDX $a0
	BMI $a3f9
	JSR $903b
La3f9:
	LDX $a1
	BMI $a400
	JSR $903b
La400:
	LDX $a2
	BMI $a407
	JSR $903b
La407:
	LDX $a3
	BMI $a40e
	JSR $903b
La40e:
	LDX $c6
	LDA $cf
	BPL $a41c
	LDA $05f2,X
	BMI $a41c
	RTS
La41c:
	LDX $a4
	BMI $a47a
	STX $c0
	LDA $8150
	AND $815f,X
	ORA $ff,X
	BNE $a438
	LDA #$ff
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
La438:
	LDA $8150
	AND $8161,X
	ORA $01,X
	BNE $a44e
	LDA #$01
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
La44e:
	LDA $8150
	AND $8154,X
	ORA $f4,X
	BNE $a464
	LDA #$f4
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
La464:
	LDA $8150
	AND $816c,X
	ORA $0c,X
	BNE $a47a
	LDA #$0c
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
La47a:
	LDX $a5
	BPL $a483
	JMP $a6af
La483:
	STX $c0
	LDA $ff,X
	BEQ $a48e
	JMP $a51a
La48e:
	LDA #$ff
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
	LDA $fe,X
	BNE $a51a
	LDA #$fe
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
	LDA $fd,X
	BNE $a51a
	LDA #$fd
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
	LDA $fc,X
	BNE $a51a
	LDA #$fc
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
	LDA $fb,X
	BNE $a51a
	LDA #$fb
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
	LDA $fa,X
	BNE $a51a
	LDA #$fa
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
	LDA $f9,X
	BNE $a51a
	LDA #$f9
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
	LDA $f8,X
	BNE $a51a
	LDA #$f8
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
	LDA $f7,X
	BNE $a51a
	LDA #$f7
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
La51a:
	LDA $01,X
	BEQ $a523
	JMP $a5af
La523:
	LDA #$01
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
	LDA $02,X
	BNE $a5af
	LDA #$02
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
	LDA $03,X
	BNE $a5af
	LDA #$03
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
	LDA $04,X
	BNE $a5af
	LDA #$04
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
	LDA $05,X
	BNE $a5af
	LDA #$05
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
	LDA $06,X
	BNE $a5af
	LDA #$06
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
	LDA $07,X
	BNE $a5af
	LDA #$07
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
	LDA $08,X
	BNE $a5af
	LDA #$08
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
	LDA $09,X
	BNE $a5af
	LDA #$09
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
La5af:
	LDA $f4,X
	BNE $a62f
	LDA #$f4
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
	LDA $e8,X
	BNE $a62f
	LDA #$e8
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
	LDA $dc,X
	BNE $a62f
	LDA #$dc
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
	LDA $d0,X
	BNE $a62f
	LDA #$d0
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
	LDA $c4,X
	BNE $a62f
	LDA #$c4
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
	LDA $b8,X
	BNE $a62f
	LDA #$b8
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
	LDA $ac,X
	BNE $a62f
	LDA #$ac
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
	LDA $a0,X
	BNE $a62f
	LDA #$a0
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
La62f:
	LDA $0c,X
	BNE $a6af
	LDA #$0c
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
	LDA $18,X
	BNE $a6af
	LDA #$18
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
	LDA $24,X
	BNE $a6af
	LDA #$24
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
	LDA $30,X
	BNE $a6af
	LDA #$30
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
	LDA $3c,X
	BNE $a6af
	LDA #$3c
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
	LDA $48,X
	BNE $a6af
	LDA #$48
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
	LDA $54,X
	BNE $a6af
	LDA #$54
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
	LDA $60,X
	BNE $a6af
	LDA #$60
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
La6af:
	LDX $a6
	BPL $a6b8
	JMP $a8e4
La6b8:
	STX $c0
	LDA $ff,X
	BEQ $a6c3
	JMP $a74f
La6c3:
	LDA #$ff
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
	LDA $fe,X
	BNE $a74f
	LDA #$fe
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
	LDA $fd,X
	BNE $a74f
	LDA #$fd
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
	LDA $fc,X
	BNE $a74f
	LDA #$fc
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
	LDA $fb,X
	BNE $a74f
	LDA #$fb
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
	LDA $fa,X
	BNE $a74f
	LDA #$fa
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
	LDA $f9,X
	BNE $a74f
	LDA #$f9
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
	LDA $f8,X
	BNE $a74f
	LDA #$f8
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
	LDA $f7,X
	BNE $a74f
	LDA #$f7
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
La74f:
	LDA $01,X
	BEQ $a758
	JMP $a7e4
La758:
	LDA #$01
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
	LDA $02,X
	BNE $a7e4
	LDA #$02
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
	LDA $03,X
	BNE $a7e4
	LDA #$03
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
	LDA $04,X
	BNE $a7e4
	LDA #$04
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
	LDA $05,X
	BNE $a7e4
	LDA #$05
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
	LDA $06,X
	BNE $a7e4
	LDA #$06
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
	LDA $07,X
	BNE $a7e4
	LDA #$07
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
	LDA $08,X
	BNE $a7e4
	LDA #$08
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
	LDA $09,X
	BNE $a7e4
	LDA #$09
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
La7e4:
	LDA $f4,X
	BNE $a864
	LDA #$f4
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
	LDA $e8,X
	BNE $a864
	LDA #$e8
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
	LDA $dc,X
	BNE $a864
	LDA #$dc
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
	LDA $d0,X
	BNE $a864
	LDA #$d0
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
	LDA $c4,X
	BNE $a864
	LDA #$c4
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
	LDA $b8,X
	BNE $a864
	LDA #$b8
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
	LDA $ac,X
	BNE $a864
	LDA #$ac
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
	LDA $a0,X
	BNE $a864
	LDA #$a0
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
La864:
	LDA $0c,X
	BNE $a8e4
	LDA #$0c
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
	LDA $18,X
	BNE $a8e4
	LDA #$18
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
	LDA $24,X
	BNE $a8e4
	LDA #$24
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
	LDA $30,X
	BNE $a8e4
	LDA #$30
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
	LDA $3c,X
	BNE $a8e4
	LDA #$3c
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
	LDA $48,X
	BNE $a8e4
	LDA #$48
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
	LDA $54,X
	BNE $a8e4
	LDA #$54
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
	LDA $60,X
	BNE $a8e4
	LDA #$60
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
La8e4:
	LDX $a7
	BPL $a8ed
	JMP $ab19
La8ed:
	STX $c0
	LDA $ff,X
	BEQ $a8f8
	JMP $a984
La8f8:
	LDA #$ff
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
	LDA $fe,X
	BNE $a984
	LDA #$fe
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
	LDA $fd,X
	BNE $a984
	LDA #$fd
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
	LDA $fc,X
	BNE $a984
	LDA #$fc
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
	LDA $fb,X
	BNE $a984
	LDA #$fb
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
	LDA $fa,X
	BNE $a984
	LDA #$fa
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
	LDA $f9,X
	BNE $a984
	LDA #$f9
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
	LDA $f8,X
	BNE $a984
	LDA #$f8
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
	LDA $f7,X
	BNE $a984
	LDA #$f7
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
La984:
	LDA $01,X
	BEQ $a98d
	JMP $aa19
La98d:
	LDA #$01
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
	LDA $02,X
	BNE $aa19
	LDA #$02
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
	LDA $03,X
	BNE $aa19
	LDA #$03
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
	LDA $04,X
	BNE $aa19
	LDA #$04
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
	LDA $05,X
	BNE $aa19
	LDA #$05
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
	LDA $06,X
	BNE $aa19
	LDA #$06
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
	LDA $07,X
	BNE $aa19
	LDA #$07
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
	LDA $08,X
	BNE $aa19
	LDA #$08
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
	LDA $09,X
	BNE $aa19
	LDA #$09
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
Laa19:
	LDA $f4,X
	BNE $aa99
	LDA #$f4
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
	LDA $e8,X
	BNE $aa99
	LDA #$e8
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
	LDA $dc,X
	BNE $aa99
	LDA #$dc
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
	LDA $d0,X
	BNE $aa99
	LDA #$d0
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
	LDA $c4,X
	BNE $aa99
	LDA #$c4
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
	LDA $b8,X
	BNE $aa99
	LDA #$b8
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
	LDA $ac,X
	BNE $aa99
	LDA #$ac
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
	LDA $a0,X
	BNE $aa99
	LDA #$a0
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
Laa99:
	LDA $0c,X
	BNE $ab19
	LDA #$0c
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
	LDA $18,X
	BNE $ab19
	LDA #$18
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
	LDA $24,X
	BNE $ab19
	LDA #$24
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
	LDA $30,X
	BNE $ab19
	LDA #$30
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
	LDA $3c,X
	BNE $ab19
	LDA #$3c
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
	LDA $48,X
	BNE $ab19
	LDA #$48
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
	LDA $54,X
	BNE $ab19
	LDA #$54
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
	LDA $60,X
	BNE $ab19
	LDA #$60
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
Lab19:
	LDX $a8
	BPL $ab22
	JMP $ad4e
Lab22:
	STX $c0
	LDA $ff,X
	BEQ $ab2d
	JMP $abb9
Lab2d:
	LDA #$ff
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
	LDA $fe,X
	BNE $abb9
	LDA #$fe
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
	LDA $fd,X
	BNE $abb9
	LDA #$fd
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
	LDA $fc,X
	BNE $abb9
	LDA #$fc
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
	LDA $fb,X
	BNE $abb9
	LDA #$fb
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
	LDA $fa,X
	BNE $abb9
	LDA #$fa
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
	LDA $f9,X
	BNE $abb9
	LDA #$f9
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
	LDA $f8,X
	BNE $abb9
	LDA #$f8
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
	LDA $f7,X
	BNE $abb9
	LDA #$f7
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
Labb9:
	LDA $01,X
	BEQ $abc2
	JMP $ac4e
Labc2:
	LDA #$01
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
	LDA $02,X
	BNE $ac4e
	LDA #$02
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
	LDA $03,X
	BNE $ac4e
	LDA #$03
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
	LDA $04,X
	BNE $ac4e
	LDA #$04
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
	LDA $05,X
	BNE $ac4e
	LDA #$05
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
	LDA $06,X
	BNE $ac4e
	LDA #$06
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
	LDA $07,X
	BNE $ac4e
	LDA #$07
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
	LDA $08,X
	BNE $ac4e
	LDA #$08
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
	LDA $09,X
	BNE $ac4e
	LDA #$09
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
Lac4e:
	LDA $f4,X
	BNE $acce
	LDA #$f4
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
	LDA $e8,X
	BNE $acce
	LDA #$e8
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
	LDA $dc,X
	BNE $acce
	LDA #$dc
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
	LDA $d0,X
	BNE $acce
	LDA #$d0
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
	LDA $c4,X
	BNE $acce
	LDA #$c4
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
	LDA $b8,X
	BNE $acce
	LDA #$b8
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
	LDA $ac,X
	BNE $acce
	LDA #$ac
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
	LDA $a0,X
	BNE $acce
	LDA #$a0
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
Lacce:
	LDA $0c,X
	BNE $ad4e
	LDA #$0c
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
	LDA $18,X
	BNE $ad4e
	LDA #$18
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
	LDA $24,X
	BNE $ad4e
	LDA #$24
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
	LDA $30,X
	BNE $ad4e
	LDA #$30
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
	LDA $3c,X
	BNE $ad4e
	LDA #$3c
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
	LDA $48,X
	BNE $ad4e
	LDA #$48
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
	LDA $54,X
	BNE $ad4e
	LDA #$54
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
	LDA $60,X
	BNE $ad4e
	LDA #$60
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
Lad4e:
	LDX $a9
	BPL $ad56
	JMP $ade8
Lad56:
	STX $c0
	LDA $ff,X
	BNE $ad7c
	ORA $f2,X
	BNE $ad6c
	LDA #$f2
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
Lad6c:
	LDA $0a,X
	BNE $ad7c
	LDA #$0a
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
Lad7c:
	LDA $01,X
	BNE $ada0
	ORA $f6,X
	BNE $ad90
	LDA #$f6
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
Lad90:
	LDA $0e,X
	BNE $ada0
	LDA #$0e
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
Lada0:
	LDA $f4,X
	BNE $adc4
	ORA $e7,X
	BNE $adb4
	LDA #$e7
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
Ladb4:
	LDA $e9,X
	BNE $adc4
	LDA #$e9
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
Ladc4:
	LDA $0c,X
	BNE $ade8
	ORA $17,X
	BNE $add8
	LDA #$17
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
Ladd8:
	LDA $19,X
	BNE $ade8
	LDA #$19
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
Lade8:
	LDX $aa
	BPL $adf0
	JMP $ae82
Ladf0:
	STX $c0
	LDA $ff,X
	BNE $ae16
	ORA $f2,X
	BNE $ae06
	LDA #$f2
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
Lae06:
	LDA $0a,X
	BNE $ae16
	LDA #$0a
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
Lae16:
	LDA $01,X
	BNE $ae3a
	ORA $f6,X
	BNE $ae2a
	LDA #$f6
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
Lae2a:
	LDA $0e,X
	BNE $ae3a
	LDA #$0e
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
Lae3a:
	LDA $f4,X
	BNE $ae5e
	ORA $e7,X
	BNE $ae4e
	LDA #$e7
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
Lae4e:
	LDA $e9,X
	BNE $ae5e
	LDA #$e9
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
Lae5e:
	LDA $0c,X
	BNE $ae82
	ORA $17,X
	BNE $ae72
	LDA #$17
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
Lae72:
	LDA $19,X
	BNE $ae82
	LDA #$19
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
Lae82:
	LDX $ab
	BMI $aee0
	STX $c0
	LDA $8157
	AND $8153,X
	ORA $f3,X
	BNE $ae9e
	LDA #$f3
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
Lae9e:
	LDA $8157
	AND $816b,X
	ORA $0b,X
	BNE $aeb4
	LDA #$0b
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
Laeb4:
	LDA $8157
	AND $8155,X
	ORA $f5,X
	BNE $aeca
	LDA #$f5
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
Laeca:
	LDA $8157
	AND $816d,X
	ORA $0d,X
	BNE $aee0
	LDA #$0d
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
Laee0:
	LDX $ac
	BMI $af3e
	STX $c0
	LDA $8158
	AND $8153,X
	ORA $f3,X
	BNE $aefc
	LDA #$f3
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
Laefc:
	LDA $8158
	AND $816b,X
	ORA $0b,X
	BNE $af12
	LDA #$0b
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
Laf12:
	LDA $8158
	AND $8155,X
	ORA $f5,X
	BNE $af28
	LDA #$f5
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
Laf28:
	LDA $8158
	AND $816d,X
	ORA $0d,X
	BNE $af3e
	LDA #$0d
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
Laf3e:
	LDX $ad
	BMI $afa4
	STX $c0
	LDA $8159
	AND $8146,X
	ORA $f3,X
	ORA $e6,X
	BNE $af5c
	LDA #$e6
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
Laf5c:
	LDA $8159
	AND $8176,X
	ORA $0b,X
	ORA $16,X
	BNE $af74
	LDA #$16
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
Laf74:
	LDA $8159
	AND $814a,X
	ORA $f5,X
	ORA $ea,X
	BNE $af8c
	LDA #$ea
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
Laf8c:
	LDA $8159
	AND $817a,X
	ORA $0d,X
	ORA $1a,X
	BNE $afa4
	LDA #$1a
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
Lafa4:
	LDX $ae
	BMI $b00a
	STX $c0
	LDA $815a
	AND $8146,X
	ORA $f3,X
	ORA $e6,X
	BNE $afc2
	LDA #$e6
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
Lafc2:
	LDA $815a
	AND $8176,X
	ORA $0b,X
	ORA $16,X
	BNE $afda
	LDA #$16
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
Lafda:
	LDA $815a
	AND $814a,X
	ORA $f5,X
	ORA $ea,X
	BNE $aff2
	LDA #$ea
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
Laff2:
	LDA $815a
	AND $817a,X
	ORA $0d,X
	ORA $1a,X
	BNE $b00a
	LDA #$1a
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
Lb00a:
	LDX $af
	BMI $b052
	STX $c0
	LDA $815b
	AND $815f,X
	ORA $ff,X
	BNE $b026
	LDA #$ff
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
Lb026:
	LDA $815b
	AND $8154,X
	ORA $f4,X
	BNE $b03c
	LDA #$f4
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
Lb03c:
	LDA $815b
	AND $816c,X
	ORA $0c,X
	BNE $b052
	LDA #$0c
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
Lb052:
	LDX $b0
	BMI $b09a
	STX $c0
	LDA $815c
	AND $815f,X
	ORA $ff,X
	BNE $b06e
	LDA #$ff
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
Lb06e:
	LDA $815c
	AND $8154,X
	ORA $f4,X
	BNE $b084
	LDA #$f4
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
Lb084:
	LDA $815c
	AND $816c,X
	ORA $0c,X
	BNE $b09a
	LDA #$0c
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
Lb09a:
	LDX $b1
	BMI $b0e2
	STX $c0
	LDA $815d
	AND $815f,X
	ORA $ff,X
	BNE $b0b6
	LDA #$ff
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
Lb0b6:
	LDA $815d
	AND $8154,X
	ORA $f4,X
	BNE $b0cc
	LDA #$f4
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
Lb0cc:
	LDA $815d
	AND $816c,X
	ORA $0c,X
	BNE $b0e2
	LDA #$0c
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
Lb0e2:
	LDX $b2
	BMI $b12a
	STX $c0
	LDA $815e
	AND $815f,X
	ORA $ff,X
	BNE $b0fe
	LDA #$ff
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
Lb0fe:
	LDA $815e
	AND $8154,X
	ORA $f4,X
	BNE $b114
	LDA #$f4
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
Lb114:
	LDA $815e
	AND $816c,X
	ORA $0c,X
	BNE $b12a
	LDA #$0c
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
Lb12a:
	LDX $b3
	BMI $b172
	STX $c0
	LDA $815f
	AND $815f,X
	ORA $ff,X
	BNE $b146
	LDA #$ff
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
Lb146:
	LDA $815f
	AND $8154,X
	ORA $f4,X
	BNE $b15c
	LDA #$f4
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
Lb15c:
	LDA $815f
	AND $816c,X
	ORA $0c,X
	BNE $b172
	LDA #$0c
	CLC
	ADC $c0
	STA $c1
	JSR $b55f
	LDX $c0
Lb172:
	RTS
}

void sub_b1d7()
{
	goto Lb1d7;
Lb18c:
	LDA $c1
	PHA
	LDA $04b1,X
	LDY $04c1,X
	TAX
	LDA $0000,Y
	STA $00,X
	LDA #$00
	STA $0000,Y
	STX $c1
	JSR $8049
	BEQ $b1c0
	LDX $c6
	LDA $04b1,X
	LDY $04c1,X
	TAX
	LDA $00,X
	STA $0000,Y
	LDA #$00
	STA $00,X
	PLA
	STA $c1
	JMP $b281
Lb1c0:
	LDX $c6
	LDA $04b1,X
	LDY $04c1,X
	TAX
	LDA $00,X
	STA $0000,Y
	LDA #$00
	STA $00,X
	PLA
	STA $c1
	RTS
Lb1d7:
	LDX $c6
	CPX #$08
	BCS $b1fd
	LDA $0498,X
	CMP $c1
	BNE $b1eb
	LDA $0490,X
	CMP $c0
	BEQ $b1f9
Lb1eb:
	LDA $04a8,X
	CMP $c1
	BNE $b1fd
	LDA $04a0,X
	CMP $c0
	BNE $b1fd
Lb1f9:
	RTS
Lb1fd:
	LDA $04c0,X
	CMP $c0
	BNE $b281
	LDA $04b0,X
	CMP $c1
	BNE $b281
	LDA $04d0,X
	BNE $b281
	LDA $04d1,X
	BNE $b281
	LDY $04c1,X
	LDA $0000,Y
	TAY
	LDA $81ba,Y
	AND #$c8
	BNE $b22b
	LDA $06f2,X
	BMI $b25a
	JMP $b18c
Lb22b:
	AND #$80
	BNE $b242
	SEC
	LDA $04c1,X
	SBC $04b1,X
	CMP #$01
	BEQ $b281
Lb23a:
	LDA $06f2,X
	BMI $b25a
	JMP $b18c
Lb242:
	SEC
	LDA $04b1,X
	SBC $04c1,X
	TAY
	LDA $8454,Y
	CLC
	ADC $04c1,X
	TAY
	LDA $0000,Y
	BEQ $b23a
	JMP $b281
Lb25a:
	RTS
Lb281:
	CPX #$07
	BCS $b298
	LDA $0480,X
	BMI $b298
	CMP $c0
	BNE $b29c
	LDA $0488,X
	CMP $c1
	BNE $b29c
	RTS
Lb298:
	JMP $b392
Lb29c:
	SEC
	LDA $0772,X
	SBC $0672,X
	LDA $07f2,X
	SBC $06f2,X
	BCC $b298
	LDA $0672,X
	CLC
	ADC #$01
	STA $0673,X
	LDA $06f2,X
	ADC #$00
	STA $06f3,X
	LDX $c6
	LDA $c8
	STA $04e2,X
	LDA $c9
	STA $04f2,X
	LDA $c0
	STA $04b2,X
	LDA $c1
	STA $04c2,X
	TAY
	LDA $0000,Y
	STA $04d2,X
	BEQ $b2fd
	TAX
	LDA #$ff
	STA $84,X
	LDA $88bf,X
	STA $ca
	LDA $88df,X
	STA $cb
	LDA $c8
	CLC
	ADC ($ca),Y
	BCC $b2f3
	INC $c9
Lb2f3:
	STA $c8
	LDA $c9
	CLC
	ADC $88ff,X
	STA $c9
Lb2fd:
	LDX $c0
	LDA $00,X
	STA $0000,Y
	TAX
	STY $84,X
	LDA $88bf,X
	STA $ca
	LDA $88df,X
	STA $cb
	LDA $c8
	CLC
	ADC ($ca),Y
	BCC $b31a
	INC $c9
Lb31a:
	LDY $c0
	LDX #$00
	STX $00,Y
	SEC
	SBC ($ca),Y
	BCS $b327
	DEC $c9
Lb327:
	STA $c8
	LDX $c6
	LDA $05f2,X
	CMP #$f0
	BPL $b348
	LDA $04c1,X
	CMP $c1
	BEQ $b348
	STA $c0
	LDA $a4
	BMI $b348
	LDA $94
	STA $c1
	JSR $8049
	BEQ $b36a
Lb348:
	INC $c6
	LDA $cf
	PHA
	JSR $a211
	PLA
	STA $cf
	DEC $c6
	LDX $c6
	SEC
	LDA $0672,X
	SBC $0773,X
	LDA $06f2,X
	SBC $07f3,X
	BCS $b36a
	JMP $b424
Lb36a:
	LDX $c6
	LDA $04e2,X
	STA $c8
	LDA $04f2,X
	STA $c9
	LDA $04b2,X
	STA $c0
	LDY $04c2,X
	STY $c1
	LDA $04d2,X
	TAX
	STY $84,X
	LDX $00,Y
	STA $0000,Y
	LDY $c0
	STY $84,X
	STX $00,Y
	RTS
Lb392:
	LDX $c6
	LDA $c8
	STA $04e2,X
	LDA $c9
	STA $04f2,X
	LDA $c0
	STA $04b2,X
	LDA $c1
	STA $04c2,X
	TAY
	LDA $0000,Y
	STA $04d2,X
	BEQ $b3d3
	TAX
	LDA #$ff
	STA $84,X
	LDA $88bf,X
	STA $ca
	LDA $88df,X
	STA $cb
	LDA $c8
	CLC
	ADC ($ca),Y
	BCC $b3c9
	INC $c9
Lb3c9:
	STA $c8
	LDA $c9
	CLC
	ADC $88ff,X
	STA $c9
Lb3d3:
	LDX $c0
	LDA $00,X
	STA $0000,Y
	TAX
	STY $84,X
	LDA $88bf,X
	STA $ca
	LDA $88df,X
	STA $cb
	LDA $c8
	CLC
	ADC ($ca),Y
	BCC $b3f0
	INC $c9
Lb3f0:
	LDY $c0
	LDX #$00
	STX $00,Y
	SEC
	SBC ($ca),Y
	BCS $b3fd
	DEC $c9
Lb3fd:
	STA $c8
	LDX $c6
	LDA $05f2,X
	CMP #$f0
	BPL $b424
	LDA $04c1,X
	CMP $c1
	BEQ $b424
	STA $c0
	LDA $a4
	BMI $b424
	LDA $94
	STA $c1
	JSR $8049
	BNE $b422
	JMP $b36a
Lb422:
	LDX $c6
Lb424:
	LDA $0671,X
	STA $0673,X
	LDA $06f1,X
	STA $06f3,X
	INC $c6
	LDA $cf
	PHA
	JSR $a211
	PLA
	STA $cf
	DEC $c6
	LDX $c6
	LDA $04e2,X
	STA $c8
	LDA $04f2,X
	STA $c9
	LDA $04b2,X
	STA $c0
	LDY $04c2,X
	STY $c1
	LDA $04d2,X
	TAX
	STY $84,X
	LDX $00,Y
	STA $0000,Y
	LDY $c0
	STY $84,X
	STX $00,Y
	LDX $c6
	SEC
	LDA $0772,X
	SBC $0773,X
	LDA $07f2,X
	SBC $07f3,X
	BCC $b477
	RTS
Lb477:
	LDA $0773,X
	STA $0772,X
	LDA $07f3,X
	STA $07f2,X
	CPX #$07
	BCS $b4a7
	LDY $b174,X
	LDA $c0
	STA $0400,Y
	LDA $c1
	STA $0408,Y
	JMP $b49f
Lb498:
	LDA $0418,Y
	STA $0409,Y
	INY
Lb49f:
	LDA $0410,Y
	STA $0401,Y
	BPL $b498
Lb4a7:
	SEC
	LDA $0672,X
	SBC $0772,X
	LDA $06f2,X
	SBC $07f2,X
	BCC $b4b8
	RTS
Lb4b8:
	SEC
	LDA $0772,X
	SBC $0671,X
	LDA $07f2,X
	SBC $06f1,X
	BCS $b4d5
	LDA $0772,X
	STA $0672,X
	LDA $07f2,X
	STA $06f2,X
	RTS
Lb4d5:
	CPX #$08
	BCS $b50d
	LDA $05f2,X
	BMI $b50d
	BEQ $b4f7
	LDA $0490,X
	BMI $b503
	LDA $c0
	STA $04a0,X
	LDA $c1
	STA $04a8,X
	LDA $0572,X
	TAX
	TXS
	RTS
Lb4f7:
	LDA $0490,X
	STA $04a0,X
	LDA $0498,X
	STA $04a8,X
Lb503:
	LDA $c0
	STA $0490,X
	LDA $c1
	STA $0498,X
Lb50d:
	LDA $0572,X
	TAX
	TXS
	RTS
}

void sub_b1fb()
{
	goto Lb1fb;
Lb18c:
	LDA $c1
	PHA
	LDA $04b1,X
	LDY $04c1,X
	TAX
	LDA $0000,Y
	STA $00,X
	LDA #$00
	STA $0000,Y
	STX $c1
	JSR $8049
	BEQ $b1c0
	LDX $c6
	LDA $04b1,X
	LDY $04c1,X
	TAX
	LDA $00,X
	STA $0000,Y
	LDA #$00
	STA $00,X
	PLA
	STA $c1
	JMP $b281
Lb1c0:
	LDX $c6
	LDA $04b1,X
	LDY $04c1,X
	TAX
	LDA $00,X
	STA $0000,Y
	LDA #$00
	STA $00,X
	PLA
	STA $c1
	RTS
Lb1fb:
	LDX $c6
	LDA $04c0,X
	CMP $c0
	BNE $b281
	LDA $04b0,X
	CMP $c1
	BNE $b281
	LDA $04d0,X
	BNE $b281
	LDA $04d1,X
	BNE $b281
	LDY $04c1,X
	LDA $0000,Y
	TAY
	LDA $81ba,Y
	AND #$c8
	BNE $b22b
	LDA $06f2,X
	BMI $b25a
	JMP $b18c
Lb22b:
	AND #$80
	BNE $b242
	SEC
	LDA $04c1,X
	SBC $04b1,X
	CMP #$01
	BEQ $b281
Lb23a:
	LDA $06f2,X
	BMI $b25a
	JMP $b18c
Lb242:
	SEC
	LDA $04b1,X
	SBC $04c1,X
	TAY
	LDA $8454,Y
	CLC
	ADC $04c1,X
	TAY
	LDA $0000,Y
	BEQ $b23a
	JMP $b281
Lb25a:
	RTS
Lb281:
	CPX #$07
	BCS $b298
	LDA $0480,X
	BMI $b298
	CMP $c0
	BNE $b29c
	LDA $0488,X
	CMP $c1
	BNE $b29c
	RTS
Lb298:
	JMP $b392
Lb29c:
	SEC
	LDA $0772,X
	SBC $0672,X
	LDA $07f2,X
	SBC $06f2,X
	BCC $b298
	LDA $0672,X
	CLC
	ADC #$01
	STA $0673,X
	LDA $06f2,X
	ADC #$00
	STA $06f3,X
	LDX $c6
	LDA $c8
	STA $04e2,X
	LDA $c9
	STA $04f2,X
	LDA $c0
	STA $04b2,X
	LDA $c1
	STA $04c2,X
	TAY
	LDA $0000,Y
	STA $04d2,X
	BEQ $b2fd
	TAX
	LDA #$ff
	STA $84,X
	LDA $88bf,X
	STA $ca
	LDA $88df,X
	STA $cb
	LDA $c8
	CLC
	ADC ($ca),Y
	BCC $b2f3
	INC $c9
Lb2f3:
	STA $c8
	LDA $c9
	CLC
	ADC $88ff,X
	STA $c9
Lb2fd:
	LDX $c0
	LDA $00,X
	STA $0000,Y
	TAX
	STY $84,X
	LDA $88bf,X
	STA $ca
	LDA $88df,X
	STA $cb
	LDA $c8
	CLC
	ADC ($ca),Y
	BCC $b31a
	INC $c9
Lb31a:
	LDY $c0
	LDX #$00
	STX $00,Y
	SEC
	SBC ($ca),Y
	BCS $b327
	DEC $c9
Lb327:
	STA $c8
	LDX $c6
	LDA $05f2,X
	CMP #$f0
	BPL $b348
	LDA $04c1,X
	CMP $c1
	BEQ $b348
	STA $c0
	LDA $a4
	BMI $b348
	LDA $94
	STA $c1
	JSR $8049
	BEQ $b36a
Lb348:
	INC $c6
	LDA $cf
	PHA
	JSR $a211
	PLA
	STA $cf
	DEC $c6
	LDX $c6
	SEC
	LDA $0672,X
	SBC $0773,X
	LDA $06f2,X
	SBC $07f3,X
	BCS $b36a
	JMP $b424
Lb36a:
	LDX $c6
	LDA $04e2,X
	STA $c8
	LDA $04f2,X
	STA $c9
	LDA $04b2,X
	STA $c0
	LDY $04c2,X
	STY $c1
	LDA $04d2,X
	TAX
	STY $84,X
	LDX $00,Y
	STA $0000,Y
	LDY $c0
	STY $84,X
	STX $00,Y
	RTS
Lb392:
	LDX $c6
	LDA $c8
	STA $04e2,X
	LDA $c9
	STA $04f2,X
	LDA $c0
	STA $04b2,X
	LDA $c1
	STA $04c2,X
	TAY
	LDA $0000,Y
	STA $04d2,X
	BEQ $b3d3
	TAX
	LDA #$ff
	STA $84,X
	LDA $88bf,X
	STA $ca
	LDA $88df,X
	STA $cb
	LDA $c8
	CLC
	ADC ($ca),Y
	BCC $b3c9
	INC $c9
Lb3c9:
	STA $c8
	LDA $c9
	CLC
	ADC $88ff,X
	STA $c9
Lb3d3:
	LDX $c0
	LDA $00,X
	STA $0000,Y
	TAX
	STY $84,X
	LDA $88bf,X
	STA $ca
	LDA $88df,X
	STA $cb
	LDA $c8
	CLC
	ADC ($ca),Y
	BCC $b3f0
	INC $c9
Lb3f0:
	LDY $c0
	LDX #$00
	STX $00,Y
	SEC
	SBC ($ca),Y
	BCS $b3fd
	DEC $c9
Lb3fd:
	STA $c8
	LDX $c6
	LDA $05f2,X
	CMP #$f0
	BPL $b424
	LDA $04c1,X
	CMP $c1
	BEQ $b424
	STA $c0
	LDA $a4
	BMI $b424
	LDA $94
	STA $c1
	JSR $8049
	BNE $b422
	JMP $b36a
Lb422:
	LDX $c6
Lb424:
	LDA $0671,X
	STA $0673,X
	LDA $06f1,X
	STA $06f3,X
	INC $c6
	LDA $cf
	PHA
	JSR $a211
	PLA
	STA $cf
	DEC $c6
	LDX $c6
	LDA $04e2,X
	STA $c8
	LDA $04f2,X
	STA $c9
	LDA $04b2,X
	STA $c0
	LDY $04c2,X
	STY $c1
	LDA $04d2,X
	TAX
	STY $84,X
	LDX $00,Y
	STA $0000,Y
	LDY $c0
	STY $84,X
	STX $00,Y
	LDX $c6
	SEC
	LDA $0772,X
	SBC $0773,X
	LDA $07f2,X
	SBC $07f3,X
	BCC $b477
	RTS
Lb477:
	LDA $0773,X
	STA $0772,X
	LDA $07f3,X
	STA $07f2,X
	CPX #$07
	BCS $b4a7
	LDY $b174,X
	LDA $c0
	STA $0400,Y
	LDA $c1
	STA $0408,Y
	JMP $b49f
Lb498:
	LDA $0418,Y
	STA $0409,Y
	INY
Lb49f:
	LDA $0410,Y
	STA $0401,Y
	BPL $b498
Lb4a7:
	SEC
	LDA $0672,X
	SBC $0772,X
	LDA $06f2,X
	SBC $07f2,X
	BCC $b4b8
	RTS
Lb4b8:
	SEC
	LDA $0772,X
	SBC $0671,X
	LDA $07f2,X
	SBC $06f1,X
	BCS $b4d5
	LDA $0772,X
	STA $0672,X
	LDA $07f2,X
	STA $06f2,X
	RTS
Lb4d5:
	CPX #$08
	BCS $b50d
	LDA $05f2,X
	BMI $b50d
	BEQ $b4f7
	LDA $0490,X
	BMI $b503
	LDA $c0
	STA $04a0,X
	LDA $c1
	STA $04a8,X
	LDA $0572,X
	TAX
	TXS
	RTS
Lb4f7:
	LDA $0490,X
	STA $04a0,X
	LDA $0498,X
	STA $04a8,X
Lb503:
	LDA $c0
	STA $0490,X
	LDA $c1
	STA $0498,X
Lb50d:
	LDA $0572,X
	TAX
	TXS
	RTS
}

void sub_b25b()
{
	LDX $c6
	CPX #$08
	BCS $b281
	LDA $0498,X
	CMP $c1
	BNE $b26f
	LDA $0490,X
	CMP $c0
	BEQ $b27d
Lb26f:
	LDA $04a8,X
	CMP $c1
	BNE $b281
	LDA $04a0,X
	CMP $c0
	BNE $b281
Lb27d:
	RTS
Lb281:
	CPX #$07
	BCS $b298
	LDA $0480,X
	BMI $b298
	CMP $c0
	BNE $b29c
	LDA $0488,X
	CMP $c1
	BNE $b29c
	RTS
Lb298:
	JMP $b392
Lb29c:
	SEC
	LDA $0772,X
	SBC $0672,X
	LDA $07f2,X
	SBC $06f2,X
	BCC $b298
	LDA $0672,X
	CLC
	ADC #$01
	STA $0673,X
	LDA $06f2,X
	ADC #$00
	STA $06f3,X
	LDX $c6
	LDA $c8
	STA $04e2,X
	LDA $c9
	STA $04f2,X
	LDA $c0
	STA $04b2,X
	LDA $c1
	STA $04c2,X
	TAY
	LDA $0000,Y
	STA $04d2,X
	BEQ $b2fd
	TAX
	LDA #$ff
	STA $84,X
	LDA $88bf,X
	STA $ca
	LDA $88df,X
	STA $cb
	LDA $c8
	CLC
	ADC ($ca),Y
	BCC $b2f3
	INC $c9
Lb2f3:
	STA $c8
	LDA $c9
	CLC
	ADC $88ff,X
	STA $c9
Lb2fd:
	LDX $c0
	LDA $00,X
	STA $0000,Y
	TAX
	STY $84,X
	LDA $88bf,X
	STA $ca
	LDA $88df,X
	STA $cb
	LDA $c8
	CLC
	ADC ($ca),Y
	BCC $b31a
	INC $c9
Lb31a:
	LDY $c0
	LDX #$00
	STX $00,Y
	SEC
	SBC ($ca),Y
	BCS $b327
	DEC $c9
Lb327:
	STA $c8
	LDX $c6
	LDA $05f2,X
	CMP #$f0
	BPL $b348
	LDA $04c1,X
	CMP $c1
	BEQ $b348
	STA $c0
	LDA $a4
	BMI $b348
	LDA $94
	STA $c1
	JSR $8049
	BEQ $b36a
Lb348:
	INC $c6
	LDA $cf
	PHA
	JSR $a211
	PLA
	STA $cf
	DEC $c6
	LDX $c6
	SEC
	LDA $0672,X
	SBC $0773,X
	LDA $06f2,X
	SBC $07f3,X
	BCS $b36a
	JMP $b424
Lb36a:
	LDX $c6
	LDA $04e2,X
	STA $c8
	LDA $04f2,X
	STA $c9
	LDA $04b2,X
	STA $c0
	LDY $04c2,X
	STY $c1
	LDA $04d2,X
	TAX
	STY $84,X
	LDX $00,Y
	STA $0000,Y
	LDY $c0
	STY $84,X
	STX $00,Y
	RTS
Lb392:
	LDX $c6
	LDA $c8
	STA $04e2,X
	LDA $c9
	STA $04f2,X
	LDA $c0
	STA $04b2,X
	LDA $c1
	STA $04c2,X
	TAY
	LDA $0000,Y
	STA $04d2,X
	BEQ $b3d3
	TAX
	LDA #$ff
	STA $84,X
	LDA $88bf,X
	STA $ca
	LDA $88df,X
	STA $cb
	LDA $c8
	CLC
	ADC ($ca),Y
	BCC $b3c9
	INC $c9
Lb3c9:
	STA $c8
	LDA $c9
	CLC
	ADC $88ff,X
	STA $c9
Lb3d3:
	LDX $c0
	LDA $00,X
	STA $0000,Y
	TAX
	STY $84,X
	LDA $88bf,X
	STA $ca
	LDA $88df,X
	STA $cb
	LDA $c8
	CLC
	ADC ($ca),Y
	BCC $b3f0
	INC $c9
Lb3f0:
	LDY $c0
	LDX #$00
	STX $00,Y
	SEC
	SBC ($ca),Y
	BCS $b3fd
	DEC $c9
Lb3fd:
	STA $c8
	LDX $c6
	LDA $05f2,X
	CMP #$f0
	BPL $b424
	LDA $04c1,X
	CMP $c1
	BEQ $b424
	STA $c0
	LDA $a4
	BMI $b424
	LDA $94
	STA $c1
	JSR $8049
	BNE $b422
	JMP $b36a
Lb422:
	LDX $c6
Lb424:
	LDA $0671,X
	STA $0673,X
	LDA $06f1,X
	STA $06f3,X
	INC $c6
	LDA $cf
	PHA
	JSR $a211
	PLA
	STA $cf
	DEC $c6
	LDX $c6
	LDA $04e2,X
	STA $c8
	LDA $04f2,X
	STA $c9
	LDA $04b2,X
	STA $c0
	LDY $04c2,X
	STY $c1
	LDA $04d2,X
	TAX
	STY $84,X
	LDX $00,Y
	STA $0000,Y
	LDY $c0
	STY $84,X
	STX $00,Y
	LDX $c6
	SEC
	LDA $0772,X
	SBC $0773,X
	LDA $07f2,X
	SBC $07f3,X
	BCC $b477
	RTS
Lb477:
	LDA $0773,X
	STA $0772,X
	LDA $07f3,X
	STA $07f2,X
	CPX #$07
	BCS $b4a7
	LDY $b174,X
	LDA $c0
	STA $0400,Y
	LDA $c1
	STA $0408,Y
	JMP $b49f
Lb498:
	LDA $0418,Y
	STA $0409,Y
	INY
Lb49f:
	LDA $0410,Y
	STA $0401,Y
	BPL $b498
Lb4a7:
	SEC
	LDA $0672,X
	SBC $0772,X
	LDA $06f2,X
	SBC $07f2,X
	BCC $b4b8
	RTS
Lb4b8:
	SEC
	LDA $0772,X
	SBC $0671,X
	LDA $07f2,X
	SBC $06f1,X
	BCS $b4d5
	LDA $0772,X
	STA $0672,X
	LDA $07f2,X
	STA $06f2,X
	RTS
Lb4d5:
	CPX #$08
	BCS $b50d
	LDA $05f2,X
	BMI $b50d
	BEQ $b4f7
	LDA $0490,X
	BMI $b503
	LDA $c0
	STA $04a0,X
	LDA $c1
	STA $04a8,X
	LDA $0572,X
	TAX
	TXS
	RTS
Lb4f7:
	LDA $0490,X
	STA $04a0,X
	LDA $0498,X
	STA $04a8,X
Lb503:
	LDA $c0
	STA $0490,X
	LDA $c1
	STA $0498,X
Lb50d:
	LDA $0572,X
	TAX
	TXS
	RTS
}

void sub_b27f()
{
	LDX $c6
	CPX #$07
	BCS $b298
	LDA $0480,X
	BMI $b298
	CMP $c0
	BNE $b29c
	LDA $0488,X
	CMP $c1
	BNE $b29c
	RTS
Lb298:
	JMP $b392
Lb29c:
	SEC
	LDA $0772,X
	SBC $0672,X
	LDA $07f2,X
	SBC $06f2,X
	BCC $b298
	LDA $0672,X
	CLC
	ADC #$01
	STA $0673,X
	LDA $06f2,X
	ADC #$00
	STA $06f3,X
	LDX $c6
	LDA $c8
	STA $04e2,X
	LDA $c9
	STA $04f2,X
	LDA $c0
	STA $04b2,X
	LDA $c1
	STA $04c2,X
	TAY
	LDA $0000,Y
	STA $04d2,X
	BEQ $b2fd
	TAX
	LDA #$ff
	STA $84,X
	LDA $88bf,X
	STA $ca
	LDA $88df,X
	STA $cb
	LDA $c8
	CLC
	ADC ($ca),Y
	BCC $b2f3
	INC $c9
Lb2f3:
	STA $c8
	LDA $c9
	CLC
	ADC $88ff,X
	STA $c9
Lb2fd:
	LDX $c0
	LDA $00,X
	STA $0000,Y
	TAX
	STY $84,X
	LDA $88bf,X
	STA $ca
	LDA $88df,X
	STA $cb
	LDA $c8
	CLC
	ADC ($ca),Y
	BCC $b31a
	INC $c9
Lb31a:
	LDY $c0
	LDX #$00
	STX $00,Y
	SEC
	SBC ($ca),Y
	BCS $b327
	DEC $c9
Lb327:
	STA $c8
	LDX $c6
	LDA $05f2,X
	CMP #$f0
	BPL $b348
	LDA $04c1,X
	CMP $c1
	BEQ $b348
	STA $c0
	LDA $a4
	BMI $b348
	LDA $94
	STA $c1
	JSR $8049
	BEQ $b36a
Lb348:
	INC $c6
	LDA $cf
	PHA
	JSR $a211
	PLA
	STA $cf
	DEC $c6
	LDX $c6
	SEC
	LDA $0672,X
	SBC $0773,X
	LDA $06f2,X
	SBC $07f3,X
	BCS $b36a
	JMP $b424
Lb36a:
	LDX $c6
	LDA $04e2,X
	STA $c8
	LDA $04f2,X
	STA $c9
	LDA $04b2,X
	STA $c0
	LDY $04c2,X
	STY $c1
	LDA $04d2,X
	TAX
	STY $84,X
	LDX $00,Y
	STA $0000,Y
	LDY $c0
	STY $84,X
	STX $00,Y
	RTS
Lb392:
	LDX $c6
	LDA $c8
	STA $04e2,X
	LDA $c9
	STA $04f2,X
	LDA $c0
	STA $04b2,X
	LDA $c1
	STA $04c2,X
	TAY
	LDA $0000,Y
	STA $04d2,X
	BEQ $b3d3
	TAX
	LDA #$ff
	STA $84,X
	LDA $88bf,X
	STA $ca
	LDA $88df,X
	STA $cb
	LDA $c8
	CLC
	ADC ($ca),Y
	BCC $b3c9
	INC $c9
Lb3c9:
	STA $c8
	LDA $c9
	CLC
	ADC $88ff,X
	STA $c9
Lb3d3:
	LDX $c0
	LDA $00,X
	STA $0000,Y
	TAX
	STY $84,X
	LDA $88bf,X
	STA $ca
	LDA $88df,X
	STA $cb
	LDA $c8
	CLC
	ADC ($ca),Y
	BCC $b3f0
	INC $c9
Lb3f0:
	LDY $c0
	LDX #$00
	STX $00,Y
	SEC
	SBC ($ca),Y
	BCS $b3fd
	DEC $c9
Lb3fd:
	STA $c8
	LDX $c6
	LDA $05f2,X
	CMP #$f0
	BPL $b424
	LDA $04c1,X
	CMP $c1
	BEQ $b424
	STA $c0
	LDA $a4
	BMI $b424
	LDA $94
	STA $c1
	JSR $8049
	BNE $b422
	JMP $b36a
Lb422:
	LDX $c6
Lb424:
	LDA $0671,X
	STA $0673,X
	LDA $06f1,X
	STA $06f3,X
	INC $c6
	LDA $cf
	PHA
	JSR $a211
	PLA
	STA $cf
	DEC $c6
	LDX $c6
	LDA $04e2,X
	STA $c8
	LDA $04f2,X
	STA $c9
	LDA $04b2,X
	STA $c0
	LDY $04c2,X
	STY $c1
	LDA $04d2,X
	TAX
	STY $84,X
	LDX $00,Y
	STA $0000,Y
	LDY $c0
	STY $84,X
	STX $00,Y
	LDX $c6
	SEC
	LDA $0772,X
	SBC $0773,X
	LDA $07f2,X
	SBC $07f3,X
	BCC $b477
	RTS
Lb477:
	LDA $0773,X
	STA $0772,X
	LDA $07f3,X
	STA $07f2,X
	CPX #$07
	BCS $b4a7
	LDY $b174,X
	LDA $c0
	STA $0400,Y
	LDA $c1
	STA $0408,Y
	JMP $b49f
Lb498:
	LDA $0418,Y
	STA $0409,Y
	INY
Lb49f:
	LDA $0410,Y
	STA $0401,Y
	BPL $b498
Lb4a7:
	SEC
	LDA $0672,X
	SBC $0772,X
	LDA $06f2,X
	SBC $07f2,X
	BCC $b4b8
	RTS
Lb4b8:
	SEC
	LDA $0772,X
	SBC $0671,X
	LDA $07f2,X
	SBC $06f1,X
	BCS $b4d5
	LDA $0772,X
	STA $0672,X
	LDA $07f2,X
	STA $06f2,X
	RTS
Lb4d5:
	CPX #$08
	BCS $b50d
	LDA $05f2,X
	BMI $b50d
	BEQ $b4f7
	LDA $0490,X
	BMI $b503
	LDA $c0
	STA $04a0,X
	LDA $c1
	STA $04a8,X
	LDA $0572,X
	TAX
	TXS
	RTS
Lb4f7:
	LDA $0490,X
	STA $04a0,X
	LDA $0498,X
	STA $04a8,X
Lb503:
	LDA $c0
	STA $0490,X
	LDA $c1
	STA $0498,X
Lb50d:
	LDA $0572,X
	TAX
	TXS
	RTS
}

void sub_b55f()
{
	goto Lb55f;
Lb514:
	LDA $c1
	PHA
	LDA $04b1,X
	LDY $04c1,X
	TAX
	LDA $0000,Y
	STA $00,X
	LDA #$00
	STA $0000,Y
	STX $c1
	JSR $8049
	BEQ $b548
	LDX $c6
	LDA $04b1,X
	LDY $04c1,X
	TAX
	LDA $00,X
	STA $0000,Y
	LDA #$00
	STA $00,X
	PLA
	STA $c1
	JMP $b609
Lb548:
	LDX $c6
	LDA $04b1,X
	LDY $04c1,X
	TAX
	LDA $00,X
	STA $0000,Y
	LDA #$00
	STA $00,X
	PLA
	STA $c1
	RTS
Lb55f:
	LDX $c6
	CPX #$08
	BCS $b585
	LDA $0498,X
	CMP $c1
	BNE $b573
	LDA $0490,X
	CMP $c0
	BEQ $b581
Lb573:
	LDA $04a8,X
	CMP $c1
	BNE $b585
	LDA $04a0,X
	CMP $c0
	BNE $b585
Lb581:
	RTS
Lb585:
	LDA $04c0,X
	CMP $c0
	BNE $b609
	LDA $04b0,X
	CMP $c1
	BNE $b609
	LDA $04d0,X
	BNE $b609
	LDA $04d1,X
	BNE $b609
	LDY $04c1,X
	LDA $0000,Y
	TAY
	LDA $81ba,Y
	AND #$c8
	BNE $b5b3
	LDA $06f2,X
	BPL $b5e2
	JMP $b514
Lb5b3:
	AND #$80
	BNE $b5ca
	SEC
	LDA $04c1,X
	SBC $04b1,X
	CMP #$ff
	BEQ $b609
Lb5c2:
	LDA $06f2,X
	BPL $b5e2
	JMP $b514
Lb5ca:
	SEC
	LDA $04b1,X
	SBC $04c1,X
	TAY
	LDA $8454,Y
	CLC
	ADC $04c1,X
	TAY
	LDA $0000,Y
	BEQ $b5c2
	JMP $b609
Lb5e2:
	RTS
Lb609:
	CPX #$07
	BCS $b620
	LDA $0480,X
	BMI $b620
	CMP $c0
	BNE $b624
	LDA $0488,X
	CMP $c1
	BNE $b624
	RTS
Lb620:
	JMP $b71a
Lb624:
	SEC
	LDA $0672,X
	SBC $0772,X
	LDA $06f2,X
	SBC $07f2,X
	BCC $b620
	LDA $0672,X
	SEC
	SBC #$01
	STA $0673,X
	LDA $06f2,X
	SBC #$00
	STA $06f3,X
	LDX $c6
	LDA $c8
	STA $04e2,X
	LDA $c9
	STA $04f2,X
	LDA $c0
	STA $04b2,X
	LDA $c1
	STA $04c2,X
	TAY
	LDA $0000,Y
	STA $04d2,X
	BEQ $b685
	TAX
	LDA #$ff
	STA $84,X
	LDA $88bf,X
	STA $ca
	LDA $88df,X
	STA $cb
	LDA $c8
	SEC
	SBC ($ca),Y
	BCS $b67b
	DEC $c9
Lb67b:
	STA $c8
	LDA $c9
	SEC
	SBC $88ff,X
	STA $c9
Lb685:
	LDX $c0
	LDA $00,X
	STA $0000,Y
	TAX
	STY $84,X
	LDA $88bf,X
	STA $ca
	LDA $88df,X
	STA $cb
	LDA $c8
	SEC
	SBC ($ca),Y
	BCS $b6a2
	DEC $c9
Lb6a2:
	LDY $c0
	LDX #$00
	STX $00,Y
	CLC
	ADC ($ca),Y
	BCC $b6af
	INC $c9
Lb6af:
	STA $c8
	LDX $c6
	LDA $05f2,X
	CMP #$f0
	BPL $b6d0
	LDA $04c1,X
	CMP $c1
	BEQ $b6d0
	STA $c0
	LDA $94
	BMI $b6d0
	LDA $a4
	STA $c1
	JSR $8049
	BEQ $b6f2
Lb6d0:
	INC $c6
	LDA $cf
	PHA
	JSR $92af
	PLA
	STA $cf
	DEC $c6
	LDX $c6
	SEC
	LDA $0773,X
	SBC $0672,X
	LDA $07f3,X
	SBC $06f2,X
	BCS $b6f2
	JMP $b7ac
Lb6f2:
	LDX $c6
	LDA $04e2,X
	STA $c8
	LDA $04f2,X
	STA $c9
	LDA $04b2,X
	STA $c0
	LDY $04c2,X
	STY $c1
	LDA $04d2,X
	TAX
	STY $84,X
	LDX $00,Y
	STA $0000,Y
	LDY $c0
	STY $84,X
	STX $00,Y
	RTS
Lb71a:
	LDX $c6
	LDA $c8
	STA $04e2,X
	LDA $c9
	STA $04f2,X
	LDA $c0
	STA $04b2,X
	LDA $c1
	STA $04c2,X
	TAY
	LDA $0000,Y
	STA $04d2,X
	BEQ $b75b
	TAX
	LDA #$ff
	STA $84,X
	LDA $88bf,X
	STA $ca
	LDA $88df,X
	STA $cb
	LDA $c8
	SEC
	SBC ($ca),Y
	BCS $b751
	DEC $c9
Lb751:
	STA $c8
	LDA $c9
	SEC
	SBC $88ff,X
	STA $c9
Lb75b:
	LDX $c0
	LDA $00,X
	STA $0000,Y
	TAX
	STY $84,X
	LDA $88bf,X
	STA $ca
	LDA $88df,X
	STA $cb
	LDA $c8
	SEC
	SBC ($ca),Y
	BCS $b778
	DEC $c9
Lb778:
	LDY $c0
	LDX #$00
	STX $00,Y
	CLC
	ADC ($ca),Y
	BCC $b785
	INC $c9
Lb785:
	STA $c8
	LDX $c6
	LDA $05f2,X
	CMP #$f0
	BPL $b7ac
	LDA $04c1,X
	CMP $c1
	BEQ $b7ac
	STA $c0
	LDA $94
	BMI $b7ac
	LDA $a4
	STA $c1
	JSR $8049
	BNE $b7aa
	JMP $b6f2
Lb7aa:
	LDX $c6
Lb7ac:
	LDA $0671,X
	STA $0673,X
	LDA $06f1,X
	STA $06f3,X
	INC $c6
	LDA $cf
	PHA
	JSR $92af
	PLA
	STA $cf
	DEC $c6
	LDX $c6
	LDA $04e2,X
	STA $c8
	LDA $04f2,X
	STA $c9
	LDA $04b2,X
	STA $c0
	LDY $04c2,X
	STY $c1
	LDA $04d2,X
	TAX
	STY $84,X
	LDX $00,Y
	STA $0000,Y
	LDY $c0
	STY $84,X
	STX $00,Y
	LDX $c6
	SEC
	LDA $0773,X
	SBC $0772,X
	LDA $07f3,X
	SBC $07f2,X
	BCC $b7ff
	RTS
Lb7ff:
	LDA $0773,X
	STA $0772,X
	LDA $07f3,X
	STA $07f2,X
	CPX #$07
	BCS $b82f
	LDY $b174,X
	LDA $c0
	STA $0400,Y
	LDA $c1
	STA $0408,Y
	JMP $b827
Lb820:
	LDA $0418,Y
	STA $0409,Y
	INY
Lb827:
	LDA $0410,Y
	STA $0401,Y
	BPL $b820
Lb82f:
	SEC
	LDA $0772,X
	SBC $0672,X
	LDA $07f2,X
	SBC $06f2,X
	BCC $b840
	RTS
Lb840:
	SEC
	LDA $0671,X
	SBC $0772,X
	LDA $06f1,X
	SBC $07f2,X
	BCS $b85d
	LDA $0772,X
	STA $0672,X
	LDA $07f2,X
	STA $06f2,X
	RTS
Lb85d:
	CPX #$08
	BCS $b895
	LDA $05f2,X
	BMI $b895
	BEQ $b87f
	LDA $0490,X
	BMI $b88b
	LDA $c0
	STA $04a0,X
	LDA $c1
	STA $04a8,X
	LDA $0572,X
	TAX
	TXS
	RTS
Lb87f:
	LDA $0490,X
	STA $04a0,X
	LDA $0498,X
	STA $04a8,X
Lb88b:
	LDA $c0
	STA $0490,X
	LDA $c1
	STA $0498,X
Lb895:
	LDA $0572,X
	TAX
	TXS
	RTS
}

void sub_b583()
{
	goto Lb583;
Lb514:
	LDA $c1
	PHA
	LDA $04b1,X
	LDY $04c1,X
	TAX
	LDA $0000,Y
	STA $00,X
	LDA #$00
	STA $0000,Y
	STX $c1
	JSR $8049
	BEQ $b548
	LDX $c6
	LDA $04b1,X
	LDY $04c1,X
	TAX
	LDA $00,X
	STA $0000,Y
	LDA #$00
	STA $00,X
	PLA
	STA $c1
	JMP $b609
Lb548:
	LDX $c6
	LDA $04b1,X
	LDY $04c1,X
	TAX
	LDA $00,X
	STA $0000,Y
	LDA #$00
	STA $00,X
	PLA
	STA $c1
	RTS
Lb583:
	LDX $c6
	LDA $04c0,X
	CMP $c0
	BNE $b609
	LDA $04b0,X
	CMP $c1
	BNE $b609
	LDA $04d0,X
	BNE $b609
	LDA $04d1,X
	BNE $b609
	LDY $04c1,X
	LDA $0000,Y
	TAY
	LDA $81ba,Y
	AND #$c8
	BNE $b5b3
	LDA $06f2,X
	BPL $b5e2
	JMP $b514
Lb5b3:
	AND #$80
	BNE $b5ca
	SEC
	LDA $04c1,X
	SBC $04b1,X
	CMP #$ff
	BEQ $b609
Lb5c2:
	LDA $06f2,X
	BPL $b5e2
	JMP $b514
Lb5ca:
	SEC
	LDA $04b1,X
	SBC $04c1,X
	TAY
	LDA $8454,Y
	CLC
	ADC $04c1,X
	TAY
	LDA $0000,Y
	BEQ $b5c2
	JMP $b609
Lb5e2:
	RTS
Lb609:
	CPX #$07
	BCS $b620
	LDA $0480,X
	BMI $b620
	CMP $c0
	BNE $b624
	LDA $0488,X
	CMP $c1
	BNE $b624
	RTS
Lb620:
	JMP $b71a
Lb624:
	SEC
	LDA $0672,X
	SBC $0772,X
	LDA $06f2,X
	SBC $07f2,X
	BCC $b620
	LDA $0672,X
	SEC
	SBC #$01
	STA $0673,X
	LDA $06f2,X
	SBC #$00
	STA $06f3,X
	LDX $c6
	LDA $c8
	STA $04e2,X
	LDA $c9
	STA $04f2,X
	LDA $c0
	STA $04b2,X
	LDA $c1
	STA $04c2,X
	TAY
	LDA $0000,Y
	STA $04d2,X
	BEQ $b685
	TAX
	LDA #$ff
	STA $84,X
	LDA $88bf,X
	STA $ca
	LDA $88df,X
	STA $cb
	LDA $c8
	SEC
	SBC ($ca),Y
	BCS $b67b
	DEC $c9
Lb67b:
	STA $c8
	LDA $c9
	SEC
	SBC $88ff,X
	STA $c9
Lb685:
	LDX $c0
	LDA $00,X
	STA $0000,Y
	TAX
	STY $84,X
	LDA $88bf,X
	STA $ca
	LDA $88df,X
	STA $cb
	LDA $c8
	SEC
	SBC ($ca),Y
	BCS $b6a2
	DEC $c9
Lb6a2:
	LDY $c0
	LDX #$00
	STX $00,Y
	CLC
	ADC ($ca),Y
	BCC $b6af
	INC $c9
Lb6af:
	STA $c8
	LDX $c6
	LDA $05f2,X
	CMP #$f0
	BPL $b6d0
	LDA $04c1,X
	CMP $c1
	BEQ $b6d0
	STA $c0
	LDA $94
	BMI $b6d0
	LDA $a4
	STA $c1
	JSR $8049
	BEQ $b6f2
Lb6d0:
	INC $c6
	LDA $cf
	PHA
	JSR $92af
	PLA
	STA $cf
	DEC $c6
	LDX $c6
	SEC
	LDA $0773,X
	SBC $0672,X
	LDA $07f3,X
	SBC $06f2,X
	BCS $b6f2
	JMP $b7ac
Lb6f2:
	LDX $c6
	LDA $04e2,X
	STA $c8
	LDA $04f2,X
	STA $c9
	LDA $04b2,X
	STA $c0
	LDY $04c2,X
	STY $c1
	LDA $04d2,X
	TAX
	STY $84,X
	LDX $00,Y
	STA $0000,Y
	LDY $c0
	STY $84,X
	STX $00,Y
	RTS
Lb71a:
	LDX $c6
	LDA $c8
	STA $04e2,X
	LDA $c9
	STA $04f2,X
	LDA $c0
	STA $04b2,X
	LDA $c1
	STA $04c2,X
	TAY
	LDA $0000,Y
	STA $04d2,X
	BEQ $b75b
	TAX
	LDA #$ff
	STA $84,X
	LDA $88bf,X
	STA $ca
	LDA $88df,X
	STA $cb
	LDA $c8
	SEC
	SBC ($ca),Y
	BCS $b751
	DEC $c9
Lb751:
	STA $c8
	LDA $c9
	SEC
	SBC $88ff,X
	STA $c9
Lb75b:
	LDX $c0
	LDA $00,X
	STA $0000,Y
	TAX
	STY $84,X
	LDA $88bf,X
	STA $ca
	LDA $88df,X
	STA $cb
	LDA $c8
	SEC
	SBC ($ca),Y
	BCS $b778
	DEC $c9
Lb778:
	LDY $c0
	LDX #$00
	STX $00,Y
	CLC
	ADC ($ca),Y
	BCC $b785
	INC $c9
Lb785:
	STA $c8
	LDX $c6
	LDA $05f2,X
	CMP #$f0
	BPL $b7ac
	LDA $04c1,X
	CMP $c1
	BEQ $b7ac
	STA $c0
	LDA $94
	BMI $b7ac
	LDA $a4
	STA $c1
	JSR $8049
	BNE $b7aa
	JMP $b6f2
Lb7aa:
	LDX $c6
Lb7ac:
	LDA $0671,X
	STA $0673,X
	LDA $06f1,X
	STA $06f3,X
	INC $c6
	LDA $cf
	PHA
	JSR $92af
	PLA
	STA $cf
	DEC $c6
	LDX $c6
	LDA $04e2,X
	STA $c8
	LDA $04f2,X
	STA $c9
	LDA $04b2,X
	STA $c0
	LDY $04c2,X
	STY $c1
	LDA $04d2,X
	TAX
	STY $84,X
	LDX $00,Y
	STA $0000,Y
	LDY $c0
	STY $84,X
	STX $00,Y
	LDX $c6
	SEC
	LDA $0773,X
	SBC $0772,X
	LDA $07f3,X
	SBC $07f2,X
	BCC $b7ff
	RTS
Lb7ff:
	LDA $0773,X
	STA $0772,X
	LDA $07f3,X
	STA $07f2,X
	CPX #$07
	BCS $b82f
	LDY $b174,X
	LDA $c0
	STA $0400,Y
	LDA $c1
	STA $0408,Y
	JMP $b827
Lb820:
	LDA $0418,Y
	STA $0409,Y
	INY
Lb827:
	LDA $0410,Y
	STA $0401,Y
	BPL $b820
Lb82f:
	SEC
	LDA $0772,X
	SBC $0672,X
	LDA $07f2,X
	SBC $06f2,X
	BCC $b840
	RTS
Lb840:
	SEC
	LDA $0671,X
	SBC $0772,X
	LDA $06f1,X
	SBC $07f2,X
	BCS $b85d
	LDA $0772,X
	STA $0672,X
	LDA $07f2,X
	STA $06f2,X
	RTS
Lb85d:
	CPX #$08
	BCS $b895
	LDA $05f2,X
	BMI $b895
	BEQ $b87f
	LDA $0490,X
	BMI $b88b
	LDA $c0
	STA $04a0,X
	LDA $c1
	STA $04a8,X
	LDA $0572,X
	TAX
	TXS
	RTS
Lb87f:
	LDA $0490,X
	STA $04a0,X
	LDA $0498,X
	STA $04a8,X
Lb88b:
	LDA $c0
	STA $0490,X
	LDA $c1
	STA $0498,X
Lb895:
	LDA $0572,X
	TAX
	TXS
	RTS
}

void sub_b5e3()
{
	LDX $c6
	CPX #$08
	BCS $b609
	LDA $0498,X
	CMP $c1
	BNE $b5f7
	LDA $0490,X
	CMP $c0
	BEQ $b605
Lb5f7:
	LDA $04a8,X
	CMP $c1
	BNE $b609
	LDA $04a0,X
	CMP $c0
	BNE $b609
Lb605:
	RTS
Lb609:
	CPX #$07
	BCS $b620
	LDA $0480,X
	BMI $b620
	CMP $c0
	BNE $b624
	LDA $0488,X
	CMP $c1
	BNE $b624
	RTS
Lb620:
	JMP $b71a
Lb624:
	SEC
	LDA $0672,X
	SBC $0772,X
	LDA $06f2,X
	SBC $07f2,X
	BCC $b620
	LDA $0672,X
	SEC
	SBC #$01
	STA $0673,X
	LDA $06f2,X
	SBC #$00
	STA $06f3,X
	LDX $c6
	LDA $c8
	STA $04e2,X
	LDA $c9
	STA $04f2,X
	LDA $c0
	STA $04b2,X
	LDA $c1
	STA $04c2,X
	TAY
	LDA $0000,Y
	STA $04d2,X
	BEQ $b685
	TAX
	LDA #$ff
	STA $84,X
	LDA $88bf,X
	STA $ca
	LDA $88df,X
	STA $cb
	LDA $c8
	SEC
	SBC ($ca),Y
	BCS $b67b
	DEC $c9
Lb67b:
	STA $c8
	LDA $c9
	SEC
	SBC $88ff,X
	STA $c9
Lb685:
	LDX $c0
	LDA $00,X
	STA $0000,Y
	TAX
	STY $84,X
	LDA $88bf,X
	STA $ca
	LDA $88df,X
	STA $cb
	LDA $c8
	SEC
	SBC ($ca),Y
	BCS $b6a2
	DEC $c9
Lb6a2:
	LDY $c0
	LDX #$00
	STX $00,Y
	CLC
	ADC ($ca),Y
	BCC $b6af
	INC $c9
Lb6af:
	STA $c8
	LDX $c6
	LDA $05f2,X
	CMP #$f0
	BPL $b6d0
	LDA $04c1,X
	CMP $c1
	BEQ $b6d0
	STA $c0
	LDA $94
	BMI $b6d0
	LDA $a4
	STA $c1
	JSR $8049
	BEQ $b6f2
Lb6d0:
	INC $c6
	LDA $cf
	PHA
	JSR $92af
	PLA
	STA $cf
	DEC $c6
	LDX $c6
	SEC
	LDA $0773,X
	SBC $0672,X
	LDA $07f3,X
	SBC $06f2,X
	BCS $b6f2
	JMP $b7ac
Lb6f2:
	LDX $c6
	LDA $04e2,X
	STA $c8
	LDA $04f2,X
	STA $c9
	LDA $04b2,X
	STA $c0
	LDY $04c2,X
	STY $c1
	LDA $04d2,X
	TAX
	STY $84,X
	LDX $00,Y
	STA $0000,Y
	LDY $c0
	STY $84,X
	STX $00,Y
	RTS
Lb71a:
	LDX $c6
	LDA $c8
	STA $04e2,X
	LDA $c9
	STA $04f2,X
	LDA $c0
	STA $04b2,X
	LDA $c1
	STA $04c2,X
	TAY
	LDA $0000,Y
	STA $04d2,X
	BEQ $b75b
	TAX
	LDA #$ff
	STA $84,X
	LDA $88bf,X
	STA $ca
	LDA $88df,X
	STA $cb
	LDA $c8
	SEC
	SBC ($ca),Y
	BCS $b751
	DEC $c9
Lb751:
	STA $c8
	LDA $c9
	SEC
	SBC $88ff,X
	STA $c9
Lb75b:
	LDX $c0
	LDA $00,X
	STA $0000,Y
	TAX
	STY $84,X
	LDA $88bf,X
	STA $ca
	LDA $88df,X
	STA $cb
	LDA $c8
	SEC
	SBC ($ca),Y
	BCS $b778
	DEC $c9
Lb778:
	LDY $c0
	LDX #$00
	STX $00,Y
	CLC
	ADC ($ca),Y
	BCC $b785
	INC $c9
Lb785:
	STA $c8
	LDX $c6
	LDA $05f2,X
	CMP #$f0
	BPL $b7ac
	LDA $04c1,X
	CMP $c1
	BEQ $b7ac
	STA $c0
	LDA $94
	BMI $b7ac
	LDA $a4
	STA $c1
	JSR $8049
	BNE $b7aa
	JMP $b6f2
Lb7aa:
	LDX $c6
Lb7ac:
	LDA $0671,X
	STA $0673,X
	LDA $06f1,X
	STA $06f3,X
	INC $c6
	LDA $cf
	PHA
	JSR $92af
	PLA
	STA $cf
	DEC $c6
	LDX $c6
	LDA $04e2,X
	STA $c8
	LDA $04f2,X
	STA $c9
	LDA $04b2,X
	STA $c0
	LDY $04c2,X
	STY $c1
	LDA $04d2,X
	TAX
	STY $84,X
	LDX $00,Y
	STA $0000,Y
	LDY $c0
	STY $84,X
	STX $00,Y
	LDX $c6
	SEC
	LDA $0773,X
	SBC $0772,X
	LDA $07f3,X
	SBC $07f2,X
	BCC $b7ff
	RTS
Lb7ff:
	LDA $0773,X
	STA $0772,X
	LDA $07f3,X
	STA $07f2,X
	CPX #$07
	BCS $b82f
	LDY $b174,X
	LDA $c0
	STA $0400,Y
	LDA $c1
	STA $0408,Y
	JMP $b827
Lb820:
	LDA $0418,Y
	STA $0409,Y
	INY
Lb827:
	LDA $0410,Y
	STA $0401,Y
	BPL $b820
Lb82f:
	SEC
	LDA $0772,X
	SBC $0672,X
	LDA $07f2,X
	SBC $06f2,X
	BCC $b840
	RTS
Lb840:
	SEC
	LDA $0671,X
	SBC $0772,X
	LDA $06f1,X
	SBC $07f2,X
	BCS $b85d
	LDA $0772,X
	STA $0672,X
	LDA $07f2,X
	STA $06f2,X
	RTS
Lb85d:
	CPX #$08
	BCS $b895
	LDA $05f2,X
	BMI $b895
	BEQ $b87f
	LDA $0490,X
	BMI $b88b
	LDA $c0
	STA $04a0,X
	LDA $c1
	STA $04a8,X
	LDA $0572,X
	TAX
	TXS
	RTS
Lb87f:
	LDA $0490,X
	STA $04a0,X
	LDA $0498,X
	STA $04a8,X
Lb88b:
	LDA $c0
	STA $0490,X
	LDA $c1
	STA $0498,X
Lb895:
	LDA $0572,X
	TAX
	TXS
	RTS
}

void sub_b607()
{
	LDX $c6
	CPX #$07
	BCS $b620
	LDA $0480,X
	BMI $b620
	CMP $c0
	BNE $b624
	LDA $0488,X
	CMP $c1
	BNE $b624
	RTS
Lb620:
	JMP $b71a
Lb624:
	SEC
	LDA $0672,X
	SBC $0772,X
	LDA $06f2,X
	SBC $07f2,X
	BCC $b620
	LDA $0672,X
	SEC
	SBC #$01
	STA $0673,X
	LDA $06f2,X
	SBC #$00
	STA $06f3,X
	LDX $c6
	LDA $c8
	STA $04e2,X
	LDA $c9
	STA $04f2,X
	LDA $c0
	STA $04b2,X
	LDA $c1
	STA $04c2,X
	TAY
	LDA $0000,Y
	STA $04d2,X
	BEQ $b685
	TAX
	LDA #$ff
	STA $84,X
	LDA $88bf,X
	STA $ca
	LDA $88df,X
	STA $cb
	LDA $c8
	SEC
	SBC ($ca),Y
	BCS $b67b
	DEC $c9
Lb67b:
	STA $c8
	LDA $c9
	SEC
	SBC $88ff,X
	STA $c9
Lb685:
	LDX $c0
	LDA $00,X
	STA $0000,Y
	TAX
	STY $84,X
	LDA $88bf,X
	STA $ca
	LDA $88df,X
	STA $cb
	LDA $c8
	SEC
	SBC ($ca),Y
	BCS $b6a2
	DEC $c9
Lb6a2:
	LDY $c0
	LDX #$00
	STX $00,Y
	CLC
	ADC ($ca),Y
	BCC $b6af
	INC $c9
Lb6af:
	STA $c8
	LDX $c6
	LDA $05f2,X
	CMP #$f0
	BPL $b6d0
	LDA $04c1,X
	CMP $c1
	BEQ $b6d0
	STA $c0
	LDA $94
	BMI $b6d0
	LDA $a4
	STA $c1
	JSR $8049
	BEQ $b6f2
Lb6d0:
	INC $c6
	LDA $cf
	PHA
	JSR $92af
	PLA
	STA $cf
	DEC $c6
	LDX $c6
	SEC
	LDA $0773,X
	SBC $0672,X
	LDA $07f3,X
	SBC $06f2,X
	BCS $b6f2
	JMP $b7ac
Lb6f2:
	LDX $c6
	LDA $04e2,X
	STA $c8
	LDA $04f2,X
	STA $c9
	LDA $04b2,X
	STA $c0
	LDY $04c2,X
	STY $c1
	LDA $04d2,X
	TAX
	STY $84,X
	LDX $00,Y
	STA $0000,Y
	LDY $c0
	STY $84,X
	STX $00,Y
	RTS
Lb71a:
	LDX $c6
	LDA $c8
	STA $04e2,X
	LDA $c9
	STA $04f2,X
	LDA $c0
	STA $04b2,X
	LDA $c1
	STA $04c2,X
	TAY
	LDA $0000,Y
	STA $04d2,X
	BEQ $b75b
	TAX
	LDA #$ff
	STA $84,X
	LDA $88bf,X
	STA $ca
	LDA $88df,X
	STA $cb
	LDA $c8
	SEC
	SBC ($ca),Y
	BCS $b751
	DEC $c9
Lb751:
	STA $c8
	LDA $c9
	SEC
	SBC $88ff,X
	STA $c9
Lb75b:
	LDX $c0
	LDA $00,X
	STA $0000,Y
	TAX
	STY $84,X
	LDA $88bf,X
	STA $ca
	LDA $88df,X
	STA $cb
	LDA $c8
	SEC
	SBC ($ca),Y
	BCS $b778
	DEC $c9
Lb778:
	LDY $c0
	LDX #$00
	STX $00,Y
	CLC
	ADC ($ca),Y
	BCC $b785
	INC $c9
Lb785:
	STA $c8
	LDX $c6
	LDA $05f2,X
	CMP #$f0
	BPL $b7ac
	LDA $04c1,X
	CMP $c1
	BEQ $b7ac
	STA $c0
	LDA $94
	BMI $b7ac
	LDA $a4
	STA $c1
	JSR $8049
	BNE $b7aa
	JMP $b6f2
Lb7aa:
	LDX $c6
Lb7ac:
	LDA $0671,X
	STA $0673,X
	LDA $06f1,X
	STA $06f3,X
	INC $c6
	LDA $cf
	PHA
	JSR $92af
	PLA
	STA $cf
	DEC $c6
	LDX $c6
	LDA $04e2,X
	STA $c8
	LDA $04f2,X
	STA $c9
	LDA $04b2,X
	STA $c0
	LDY $04c2,X
	STY $c1
	LDA $04d2,X
	TAX
	STY $84,X
	LDX $00,Y
	STA $0000,Y
	LDY $c0
	STY $84,X
	STX $00,Y
	LDX $c6
	SEC
	LDA $0773,X
	SBC $0772,X
	LDA $07f3,X
	SBC $07f2,X
	BCC $b7ff
	RTS
Lb7ff:
	LDA $0773,X
	STA $0772,X
	LDA $07f3,X
	STA $07f2,X
	CPX #$07
	BCS $b82f
	LDY $b174,X
	LDA $c0
	STA $0400,Y
	LDA $c1
	STA $0408,Y
	JMP $b827
Lb820:
	LDA $0418,Y
	STA $0409,Y
	INY
Lb827:
	LDA $0410,Y
	STA $0401,Y
	BPL $b820
Lb82f:
	SEC
	LDA $0772,X
	SBC $0672,X
	LDA $07f2,X
	SBC $06f2,X
	BCC $b840
	RTS
Lb840:
	SEC
	LDA $0671,X
	SBC $0772,X
	LDA $06f1,X
	SBC $07f2,X
	BCS $b85d
	LDA $0772,X
	STA $0672,X
	LDA $07f2,X
	STA $06f2,X
	RTS
Lb85d:
	CPX #$08
	BCS $b895
	LDA $05f2,X
	BMI $b895
	BEQ $b87f
	LDA $0490,X
	BMI $b88b
	LDA $c0
	STA $04a0,X
	LDA $c1
	STA $04a8,X
	LDA $0572,X
	TAX
	TXS
	RTS
Lb87f:
	LDA $0490,X
	STA $04a0,X
	LDA $0498,X
	STA $04a8,X
Lb88b:
	LDA $c0
	STA $0490,X
	LDA $c1
	STA $0498,X
Lb895:
	LDA $0572,X
	TAX
	TXS
	RTS
}

void sub_b89c()
{
	AND #$10
	BEQ $b910
	LDX $c6
	LDA $c8
	STA $04e2,X
	LDA $c9
	STA $04f2,X
	LDA $c0
	STA $04b2,X
	LDA $c1
	STA $04c2,X
	TAY
	LDA $0000,Y
	STA $04d2,X
	BEQ $b8e1
	TAX
	LDA #$ff
	STA $84,X
	LDA $88bf,X
	STA $ca
	LDA $88df,X
	STA $cb
	LDA $c8
	CLC
	ADC ($ca),Y
	BCC $b8d7
	INC $c9
Lb8d7:
	STA $c8
	LDA $c9
	CLC
	ADC $88ff,X
	STA $c9
Lb8e1:
	LDX $c0
	LDA $00,X
	STA $0000,Y
	TAX
	STY $84,X
	LDA $88bf,X
	STA $ca
	LDA $88df,X
	STA $cb
	LDA $c8
	CLC
	ADC ($ca),Y
	BCC $b8fe
	INC $c9
Lb8fe:
	LDY $c0
	LDX #$00
	STX $00,Y
	SEC
	SBC ($ca),Y
	BCS $b90b
	DEC $c9
Lb90b:
	STA $c8
	RTS
Lb910:
	LDX $c6
	LDA $c8
	STA $04e2,X
	LDA $c9
	STA $04f2,X
	LDA $c0
	STA $04b2,X
	LDA $c1
	STA $04c2,X
	TAY
	LDA $0000,Y
	STA $04d2,X
	BEQ $b951
	TAX
	LDA #$ff
	STA $84,X
	LDA $88bf,X
	STA $ca
	LDA $88df,X
	STA $cb
	LDA $c8
	SEC
	SBC ($ca),Y
	BCS $b947
	DEC $c9
Lb947:
	STA $c8
	LDA $c9
	SEC
	SBC $88ff,X
	STA $c9
Lb951:
	LDX $c0
	LDA $00,X
	STA $0000,Y
	TAX
	STY $84,X
	LDA $88bf,X
	STA $ca
	LDA $88df,X
	STA $cb
	LDA $c8
	SEC
	SBC ($ca),Y
	BCS $b96e
	DEC $c9
Lb96e:
	LDY $c0
	LDX #$00
	STX $00,Y
	CLC
	ADC ($ca),Y
	BCC $b97b
	INC $c9
Lb97b:
	STA $c8
	RTS
}

void sub_b97e()
{
	AND #$10
	BEQ $b9ab
	LDX $c6
	LDA $04e2,X
	STA $c8
	LDA $04f2,X
	STA $c9
	LDA $04b2,X
	STA $c0
	LDY $04c2,X
	STY $c1
	LDA $04d2,X
	TAX
	STY $84,X
	LDX $00,Y
	STA $0000,Y
	LDY $c0
	STY $84,X
	STX $00,Y
	RTS
Lb9ab:
	LDX $c6
	LDA $04e2,X
	STA $c8
	LDA $04f2,X
	STA $c9
	LDA $04b2,X
	STA $c0
	LDY $04c2,X
	STY $c1
	LDA $04d2,X
	TAX
	STY $84,X
	LDX $00,Y
	STA $0000,Y
	LDY $c0
	STY $84,X
	STX $00,Y
	RTS
}

void sub_bac0()
{
	JSR $bbcd
	LDA #$10
	JSR $bc3b
	LDA #$20
	JSR $bc3b
	JSR $bdf7
	JMP $bad4
Lbad4:
	LDX #$01
	LDY #$06
	LDA $b8
	AND #$01
	BNE $bae5
	JSR $bb3d
	JMP $bae8
Lbae5:
	JSR $bb5f
Lbae8:
	LDX #$01
	LDY #$12
	LDA $b8
	AND #$01
	BEQ $baf9
	JSR $bb3d
	JMP $bafc
Lbaf9:
	JSR $bb5f
Lbafc:
	LDY #$08
	LDA $b8
	CMP #$08
	BCS $bb0b
	JSR $bb81
	JMP $bb0e
Lbb0b:
	JSR $bba7
Lbb0e:
	LDY #$14
	JSR $bb81
	LDY #$0b
	JSR $bb1f
	LDY #$17
	JSR $bb1f
	RTS
}

void sub_bb1f()
{
	JSR $fa00
	LDX #$02
	LDA #$20
	JSR $f789
	LDA #$01
	JSR $f776
	LDX $b8
	LDA $d10e,X
	ORA #$30
	JSR $f776
	JMP $fa31
Lfa31:
	PHA
	LDA $db
	STA $da
	LDA #$00
	STA $dc
	PLA
	RTS
}

void sub_bb3d()
{
	goto Lbb3d;
L0020:
	XXX $ffff,X
Lbb3d:
	JSR $fa00
	LDA #$20
	JSR $f789
	JSR $f6ad
	XXX $04
	ASL $08
	ASL A
	INY
	LDA #$20
	JSR $f789
	JSR $f6ad
	XXX $05
	XXX $09
	XXX #$4c
	AND ($fa),Y
	JMP $0020
}

void sub_bb5f()
{
	JSR $fa00
	LDA #$20
	JSR $f789
	JSR $f6ad
	XXX $00
	XXX Error!
}

void sub_bb81()
{
	JSR $fa00
	LDX #$01
	LDA #$20
	JSR $f789
	JSR $f6ad
	XXX $10
	XXX Error!
}

void sub_bba7()
{
	JSR $fa00
	LDX #$01
	LDA #$20
	JSR $f789
	JSR $f6ad
	XXX $14
	ASL $0c,X
	ASL $a2c8
	ORA ($a9,X)
	JSR $8920
	XXX $20,X
	LDA $04f6
	ORA $17,X
	ORA $4c0f
	AND ($fa),Y
	LDY $8a48
	PHA
	LDX $b8
	LDA $d08e,X
	STA $0475
	STA $047d
	LDA $d0ae,X
	STA $0476
	STA $047e
	LDA #$3b
	STA $0474
	STA $047c
	LDA #$00
	STA $0477
	STA $047f
	PLA
	TAX
	PLA
	RTS
}

void sub_bbcd()
{
	PHA
	TXA
	PHA
	LDX $b8
	LDA $d08e,X
	STA $0475
	STA $047d
	LDA $d0ae,X
	STA $0476
	STA $047e
	LDA #$3b
	STA $0474
	STA $047c
	LDA #$00
	STA $0477
	STA $047f
	PLA
	TAX
	PLA
	RTS
}

void sub_bc3b()
{
	JSR $fa00
	LSR A
	LSR A
	LSR A
	LSR A
	EOR $b8
	AND #$01
	LDY #$19
	CMP #$00
	BEQ $bc4e
	LDY #$0d
Lbc4e:
	LDX #$01
	LDA #$20
	JSR $f789
	LDA #$05
	JSR $fa19
	LDA $c7
	AND #$20
	LSR A
	LSR A
	TAX
	LDA $0476,X
	LDX #$00
	LDY #$02
	JSR $f6f3
	LDA #$3a
	JSR $f776
	LDA $c7
	AND #$20
	LSR A
	LSR A
	TAX
	LDA $0475,X
	LDX #$00
	LDY #$02
	JSR $f6f3
	JSR $fa31
	LDA $c7
	AND #$20
	LSR A
	LSR A
	TAX
	LDA $0474,X
	BNE $bca1
	LDA $0476,X
	BNE $bca1
	LDA $0475,X
	CMP #$0c
	BCS $bca1
	LDA #$06
	JSR $e883
Lbca1:
	CLC
	RTS
}

void sub_bd92()
{
	JSR $fa00
	LDA #$20
	LDX #$1a
	LDY #$03
	JSR $f789
	JSR $f6ad
	XXX $24
	ROL $28
	ROL A
	LDA #$20
	LDX #$1a
	LDY #$04
	JSR $f789
	JSR $f6ad
	XXX $25
	XXX $29
	XXX #$4c
	AND ($fa),Y
	LDY #$20
	BRK
	XXX
	LDA #$20
	LDX #$1a
	LDY #$03
	JSR $f789
	JSR $f6ad
	XXX $2c
	ROL $3e3c
	LDA #$20
	LDX #$1a
	LDY #$04
	JSR $f789
	JSR $f6ad
	XXX $2d
	XXX $3f3d
	JMP $fa31
Lfa31:
	PHA
	LDA $db
	STA $da
	LDA #$00
	STA $dc
	PLA
	RTS
}

void sub_bdbb()
{
	JSR $fa00
	LDA #$20
	LDX #$1a
	LDY #$03
	JSR $f789
	JSR $f6ad
	XXX $2c
	ROL $3e3c
	LDA #$20
	LDX #$1a
	LDY #$04
	JSR $f789
	JSR $f6ad
	XXX $2d
	XXX $3f3d
	JMP $fa31
Lfa31:
	PHA
	LDA $db
	STA $da
	LDA #$00
	STA $dc
	PLA
	RTS
}

void sub_bde5()
{
	goto Lbde5;
L0020:
	XXX $ffff,X
Lbb3d:
	JSR $fa00
	LDA #$20
	JSR $f789
	JSR $f6ad
	XXX $04
	ASL $08
	ASL A
	INY
	LDA #$20
	JSR $f789
	JSR $f6ad
	XXX $05
	XXX $09
	XXX #$4c
	AND ($fa),Y
	JMP $0020
Lbde5:
	LDX #$1a
	LDY #$03
	LDA $c7
	AND #$10
	BEQ $bdf2
	JMP $bb3d
Lbdf2:
	JMP $bb5f
}

void sub_bdf7()
{
	LDA $0388
	LDX #$1a
	LDY #$06
	JMP $be02
Lbe02:
	JSR $fa00
	PHA
	LDA #$20
	JSR $f789
	LDA #$03
	JSR $fa19
	PLA
	LDX #$00
	LDY #$03
	JSR $f6f3
	JMP $fa31
Lfa31:
	PHA
	LDA $db
	STA $da
	LDA #$00
	STA $dc
	PLA
	RTS
}

void sub_be1d()
{
	LDA $b8
	LSR A
	LSR A
	LSR A
	LDX #$0e
	LDY #$03
	JSR $be3a
	LDA $b8
	AND #$07
	CLC
	ADC #$01
	LDX #$10
	LDY #$03
	JMP $be3a
Lbe3a:
	JSR $fa00
	PHA
	LDA #$20
	JSR $f789
	LDA #$01
	JSR $fa19
	PLA
	LDX #$00
	LDY #$01
	JSR $f6f3
	JMP $fa31
Lfa31:
	PHA
	LDA $db
	STA $da
	LDA #$00
	STA $dc
	PLA
	RTS
}

void sub_be3a()
{
	JSR $fa00
	PHA
	LDA #$20
	JSR $f789
	LDA #$01
	JSR $fa19
	PLA
	LDX #$00
	LDY #$01
	JSR $f6f3
	JMP $fa31
Lfa31:
	PHA
	LDA $db
	STA $da
	LDA #$00
	STA $dc
	PLA
	RTS
}

void sub_be54()
{
	LDA #$ed
	STA $0092
	LDA #$bf
	STA $0093
	JSR $bf9c
	LDA #$20
	STA $0092
	LDA #$ba
	STA $0093
	JMP $bfcc
Lbfcc:
	JSR $f890
	JSR $f876
	LDY #$00
	LDA #$3f
	STA $2006
	STY $2006
Lbfdc:
	LDA ($92),Y
	STA $2007
	INY
	CPY #$20
	BNE $bfdc
	JSR $f881
	JSR $f89b
	RTS
}

void sub_be6f()
{
	LDA #$ed
	STA $0092
	LDA #$c3
	STA $0093
	JSR $bf9c
	LDA #$40
	STA $0092
	LDA #$ba
	STA $0093
	JMP $bfcc
Lbfcc:
	JSR $f890
	JSR $f876
	LDY #$00
	LDA #$3f
	STA $2006
	STY $2006
Lbfdc:
	LDA ($92),Y
	STA $2007
	INY
	CPY #$20
	BNE $bfdc
	JSR $f881
	JSR $f89b
	RTS
}

void sub_bea6()
{
Lbea6:
	LDA $00da
	BNE $bea6
	JSR $f890
	JSR $f8da
	JSR $f89b
	LDA #$80
	STA $0092
	LDA #$ba
	STA $0093
	JSR $bfcc
	JSR $fa00
	LDA #$20
	LDX #$0b
	LDY #$0d
	JSR $f789
	JSR $f6ad
	ORA #$47
	EOR ($4d,X)
	EOR $20
	XXX $4556
	XXX Error!
}

void sub_bf30()
{
	goto Lbf30;
Lbf0b:
	ROL $49,X
	LDA ($49),Y
	INC $da49
	STA $0447
	EOR #$b9
	ASL A
	BCC $bf1c
	EOR #$f0
Lbf1c:
	EOR #$83
	ASL A
	BCC $bf23
	EOR #$04
Lbf23:
	EOR #$48
	EOR #$5c
	EOR #$9d
	CLC
	ADC #$e1
	JMP $e1a3
Lbf30:
	LDA $00da
	BNE $bf30
	JSR $f890
	JSR $f8da
	JSR $f89b
	LDA #$a0
	STA $0092
	LDA #$ba
	STA $0093
	JSR $bfcc
	JSR $fa00
	LDA #$20
	LDX #$08
	LDY #$0d
	JSR $f789
	JSR $f6ad
	XXX $4f43
	LSR $5247
	EOR ($54,X)
	EOR $4c,X
	EOR ($54,X)
	EOR #$4f
	LSR $a953
	JSR $0aa2
	LDY #$0f
	JSR $f789
	JSR $f6ad
	ASL A
	BCC $bf0b
	STY $96,X
	TYA
	TXS
	XXX $3c9e,X
	ROL $20a9,X
	LDX #$0a
	LDY #$10
	JSR $f789
	JSR $f6ad
	ASL A
	STA ($93),Y
	STA $97,X
	STA $9d9b,Y
	XXX $3f3d,Y
	JMP $fa31
Ldc5b:
	CLC
	ADC #$1d
	ASL A
	BCS $dc63
	ADC #$d7
Ldc63:
	CLC
	ADC #$c1
	JMP $f8fb
Le1a3:
	CLC
	ADC #$9b
	CLC
	ADC #$86
	ASL A
	BCS $e1ae
	ADC #$0f
Le1ae:
	STA $045e
	JMP $dc5b
Lf8fb:
	EOR #$f8
	STA $d1
	JMP $f903
Lf903:
	LDA $0447
	EOR #$b8
	STA $d0
	JMP ($00d0)
Lfa31:
	PHA
	LDA $db
	STA $da
	LDA #$00
	STA $dc
	PLA
	RTS
}

void sub_bf9c()
{
Lbf9c:
	LDA $00da
	BNE $bf9c
	JSR $f890
	JSR $f876
	LDA $2002
	LDA #$20
	STA $2006
	LDY #$00
	STY $2006
	LDX #$04
Lbfb6:
	LDA ($92),Y
	STA $2007
	INY
	BNE $bfb6
	INC $0093
	DEX
	BNE $bfb6
	JSR $f881
	JSR $f89b
	RTS
}

void sub_bfcc()
{
	JSR $f890
	JSR $f876
	LDY #$00
	LDA #$3f
	STA $2006
	STY $2006
Lbfdc:
	LDA ($92),Y
	STA $2007
	INY
	CPY #$20
	BNE $bfdc
	JSR $f881
	JSR $f89b
	RTS
}

void sub_c7ee()
{
	LDY #$f0
	LDA #$00
	JSR $c821
	LDA #$01
	JSR $c821
	LDA #$02
	JSR $c821
	LDA #$03
	JMP $c821
Lc821:
	PHA
	TXA
	PHA
	TYA
	PHA
	TSX
	LDA $0103,X
	ASL A
	TAX
	LDA $c84b,X
	STA $00d8
	LDA $c84c,X
	STA $00d9
	LDA $c853,X
	TSX
	PHA
	LDA $0102,X
	TAX
	PLA
	JSR $f61d
	PLA
	TAY
	PLA
	TAX
	PLA
	RTS
}

void sub_c806()
{
	LDA #$00
	LDX #$24
	LDY #$17
	JSR $c821
	LDA #$01
	LDY #$47
	JSR $c821
	LDA #$02
	LDY #$77
	JSR $c821
	LDA #$03
	LDY #$a7
	PHA
	TXA
	PHA
	TYA
	PHA
	TSX
	LDA $0103,X
	ASL A
	TAX
	LDA $c84b,X
	STA $00d8
	LDA $c84c,X
	STA $00d9
	LDA $c853,X
	TSX
	PHA
	LDA $0102,X
	TAX
	PLA
	JSR $f61d
	PLA
	TAY
	PLA
	TAX
	PLA
	RTS
}

void sub_c821()
{
	PHA
	TXA
	PHA
	TYA
	PHA
	TSX
	LDA $0103,X
	ASL A
	TAX
	LDA $c84b,X
	STA $00d8
	LDA $c84c,X
	STA $00d9
	LDA $c853,X
	TSX
	PHA
	LDA $0102,X
	TAX
	PLA
	JSR $f61d
	PLA
	TAY
	PLA
	TAX
	PLA
	RTS
}

void sub_c8ad()
{
Lc8ad:
	LDA #$04
	STA $ba
	LDX #$00
	JSR $ff2c
	LDA $00e2
	EOR #$10
	STA $2000
	JSR $be54
	JSR $c906
	LDA $00e2
	STA $2000
	LDA #$00
	STA $00bd
Lc8cf:
	LDA $00e0
	AND #$80
	BNE $c8f4
	LDA $00bd
	CMP #$08
	BCC $c8cf
	JSR $c9ee
	LDA #$00
	STA $ba
	LDA #$00
	STA $00bd
	LDA #$08
	STA $b8
	JSR $d15d
	JMP $c8ad
Lc8f4:
	LDA #$00
	STA $00e0
	RTS
}

void sub_c906()
{
	LDA #$00
	LDX #$41
	LDY #$37
	JSR $c921
	LDA #$01
	LDX #$61
	NOP
	NOP
	NOP
	NOP
	NOP
	NOP
	NOP
	NOP
	NOP
	NOP
	NOP
	NOP
	NOP
	NOP
	PHA
	TXA
	PHA
	TYA
	PHA
	TSX
	LDA $0103,X
	ASL A
	TAX
	LDA $c94b,X
	STA $00d8
	LDA $c94c,X
	STA $00d9
	LDA $c853,X
	TSX
	PHA
	LDA $0102,X
	TAX
	PLA
	JSR $f61d
	PLA
	TAY
	PLA
	TAX
	PLA
	RTS
}

void sub_c921()
{
	PHA
	TXA
	PHA
	TYA
	PHA
	TSX
	LDA $0103,X
	ASL A
	TAX
	LDA $c94b,X
	STA $00d8
	LDA $c94c,X
	STA $00d9
	LDA $c853,X
	TSX
	PHA
	LDA $0102,X
	TAX
	PLA
	JSR $f61d
	PLA
	TAY
	PLA
	TAX
	PLA
	RTS
}

void sub_c9ee()
{
	JSR $f8b8
	RTS
}

void sub_ccd8()
{
	JMP $cf5e
Lcf5e:
	LDX #$80
	LDA #$07
	STA $0762
	LDA #$80
	STA $0761
	LDA #$07
	LDY #$20
	STX $00d0
	STA $00d1
	JMP $d95b
Ld95b:
	LDA $edbe,Y
	EOR #$bd
	STA ($d0),Y
	DEY
	BNE $d95b
	INC $00d0
	NOP
	NOP
	NOP
	LDA #$03
	STA $043e
	LDA #$2c
	LDY #$13
	STA ($d0),Y
	NOP
	NOP
	NOP
	LDA #$02
	STA $0456
	LDA #$74
	EOR #$14
	STA $0763
	LDA #$87
	EOR #$1a
	STA $0760
	LDA #$63
	EOR $043e
	STA $042f
	LDA #$95
	EOR $0456
	STA $044f
	RTS
}

void sub_cd26()
{
	JSR $e550
	LDA $ba
	BNE $cd4c
	LDX $b8
	LDA $d06e,X
	JSR $8597
	LDA $c0
	BMI $cd3c
	JSR $e49e
Lcd3c:
	INC $b5
	LDA $b5
	CMP #$20
	BNE $cd4a
	LDA #$7f
	AND $b6
	STA $b6
Lcd4a:
	CLC
	RTS
Lcd4c:
	LDA $b8
	CMP #$18
	BCC $cd60
	LDA $b5
	BNE $cd60
	LDA $b6
	BNE $cd60
	LDX #$08
	CPX #$08
	BEQ $cd62
Lcd60:
	LDX $b8
Lcd62:
	LDA $d06e,X
	JSR $8597
	LDA $c0
	BMI $cd6f
	JSR $e49e
Lcd6f:
	INC $b5
	BNE $cd75
	INC $b6
Lcd75:
	CLC
	RTS
}

void sub_cdbc()
{
	LDA #$64
	ASL A
	STA $044d
	ASL A
	ASL A
	SEC
	SBC #$20
	LDX #$fd
	STX $0437
	LDX #$d1
	STX $0455
	TAY
	LDX #$43
Lcdd4:
	LDA ($d0),Y
	EOR $045f
	STA $045f
	INY
	DEX
	BNE $cdd4
	JMP $cde4
Lcde4:
	JMP $e17e
Le17e:
	LDX #$54
	STX $00d0
	LDA #$c8
	STA $00d1
	TYA
	CLC
	JMP $e18e
Le18e:
	ADC #$79
	STA $045f
	INY
	LDA ($d0),Y
	STA $00d2
	INY
	LDA ($d0),Y
	STA $00d3
	JMP ($00d2)
}

void sub_d14f()
{
	LDA #$02
	STA $ba
	LDA #$10
	STA $008f
	LDA #$00
	STA $0362
	JSR $bbcd
	LDX #$00
	JSR $ff2c
	LDX $b8
	LDA $b4
	AND #$f0
	ORA $d0ce,X
	STA $b4
	JSR $dc1b
	JSR $e0bc
	JSR $e0a9
	JSR $bac0
	JSR $d928
	JSR $be1d
	LDA #$00
	STA $0388
	STA $b9
	LDA #$ff
	STA $00bb
	STA $0384
	STA $0385
	LDA #$80
	STA $b6
	LDA #$00
	STA $b5
	LDX $b8
	LDA $d0ee,X
	STA $c7
	LDA #$ff
	JSR $ffd2
Ld1a8:
	LDA $c7
	AND #$40
	BEQ $d1c3
	JSR $d501
	JSR $db20
	JSR $dba8
	LDX #$00
	JSR $d99e
	LDX #$01
	JSR $d99e
	RTS
Ld1c3:
	LDA $c7
	BPL $d1a8
	LDA $b8
	CMP #$08
	BCC $d1f1
	LDA $94
	BMI $d1f1
	LDA $a4
	BMI $d1f1
	JSR $f2c2
	BNE $d1df
	JSR $cd26
	BCC $d1f1
Ld1df:
	JSR $e550
	LDX $b8
	LDA $d06e,X
	JSR $8597
	LDA $c0
	BMI $d1f1
	JSR $e49e
Ld1f1:
	JSR $e06a
	AND $c7
	STA $c7
	JMP $d1a8
}

void sub_d15d()
{
	JSR $bbcd
	LDX #$00
	JSR $ff2c
	LDX $b8
	LDA $b4
	AND #$f0
	ORA $d0ce,X
	STA $b4
	JSR $dc1b
	JSR $e0bc
	JSR $e0a9
	JSR $bac0
	JSR $d928
	JSR $be1d
	LDA #$00
	STA $0388
	STA $b9
	LDA #$ff
	STA $00bb
	STA $0384
	STA $0385
	LDA #$80
	STA $b6
	LDA #$00
	STA $b5
	LDX $b8
	LDA $d0ee,X
	STA $c7
	LDA #$ff
	JSR $ffd2
Ld1a8:
	LDA $c7
	AND #$40
	BEQ $d1c3
	JSR $d501
	JSR $db20
	JSR $dba8
	LDX #$00
	JSR $d99e
	LDX #$01
	JSR $d99e
	RTS
Ld1c3:
	LDA $c7
	BPL $d1a8
	LDA $b8
	CMP #$08
	BCC $d1f1
	LDA $94
	BMI $d1f1
	LDA $a4
	BMI $d1f1
	JSR $f2c2
	BNE $d1df
	JSR $cd26
	BCC $d1f1
Ld1df:
	JSR $e550
	LDX $b8
	LDA $d06e,X
	JSR $8597
	LDA $c0
	BMI $d1f1
	JSR $e49e
Ld1f1:
	JSR $e06a
	AND $c7
	STA $c7
	JMP $d1a8
}

void sub_d501()
{
	LDX #$00
	LDA #$ff
	STA $0384,X
	JSR $d9f6
	LDX #$01
	LDA #$ff
	STA $0384,X
	JSR $d9f6
	RTS
}

void sub_d572()
{
	LDA $00e0
	AND #$20
	BEQ $d584
	LDA $00de
	AND #$10
	BEQ $d584
	JMP ($fffc)
Ld584:
	LDA $ba
	AND #$0f
	TAY
	LDA $d59a,Y
	PHA
	LDA $d592,Y
	PHA
	RTS
}

void sub_d5a1()
{
	LDA #$06
	STA $ba
	LDX #$03
	JSR $ff2c
	NOP
	NOP
	NOP
	JSR $ccd8
	LDA #$00
	STA $00bd
Ld5b5:
	LDA $00e0
	AND #$00
	BEQ $d5c3
	LDA $00bd
	CMP #$08
	BCC $d5b5
Ld5c3:
	LDA #$00
	STA $00e0
	RTS
}

void sub_d686()
{
	LDA #$01
	STA $ba
	LDX #$00
	JSR $ff2c
	LDA $00e2
	EOR #$10
	STA $2000
	JSR $be6f
	JSR $c806
	JSR $d744
	LDA #$00
	STA $00e0
Ld6a5:
	LDA $00e0
	AND #$80
	BEQ $d6a5
	LDA $0382
	LSR A
	LSR A
	LSR A
	LSR A
	TAX
	LDA $d6c4,X
	STA $b8
	LDA $00e2
	STA $2000
	JSR $c7ee
	RTS
}

void sub_d744()
{
	LDX #$10
	LDA #$c1
	LDY #$03
	JSR $f1a0
	LDX #$18
	LDA #$c1
	LDY #$03
	LDX #$00
	LDA #$40
	LDY #$10
	STA $0380,X
	TYA
	STA $0382,X
	JSR $d78c
	LDX #$01
	LDA #$40
	LDY #$10
	STA $0380,X
	TYA
	STA $0382,X
	RTS
}

void sub_d78c()
{
	PHA
	TXA
	PHA
	TYA
	PHA
	LDA $0382,X
	AND #$f0
	ASL A
	CLC
	ADC $0382,X
	AND #$f0
	CLC
	ADC #$10
	TAY
	LDA $0380,X
	LDA #$40
	BIT $f0a0
	PHA
	LDA $d7b8,X
	TAX
	PLA
	JSR $f1bb
	PLA
	TAY
	PLA
	TAX
	PLA
	RTS
}

void sub_d7bb()
{
	LDA #$03
	STA $ba
	LDA $00e2
	EOR #$10
	STA $2000
	LDA #$20
	STA $008f
	LDA #$00
	STA $0362
	JSR $bea6
	LDA #$00
	STA $00bd
	LDA #$0f
	STA $00bc
Ld7de:
	LDA $00bd
	CMP #$03
	BCC $d7de
	LDA $00e2
	STA $2000
	RTS
}

void sub_d7f7()
{
	LDA #$05
	STA $ba
	LDA $00e2
	EOR #$10
	STA $2000
	LDA #$30
	STA $008f
	LDA #$00
	STA $0362
	JSR $bf30
	LDA #$00
	STA $00bd
	LDA #$0f
	STA $00bc
Ld81a:
	LDA $00bd
	CMP #$03
	BCC $d81a
	LDA $00e2
	STA $2000
	RTS
}

void sub_d862()
{
	PHA
	TXA
	PHA
	LDY #$1f
	LDX #$00
Ld869:
	LDA $e088,Y
	EOR #$6f
	EOR #$b4
	JSR $e537
	INX
	DEY
	BNE $d869
	PLA
	TAX
	PLA
	TAY
	LDA #$6b
	EOR #$6c
	PHA
	LDA #$a9
	EOR #$d6
	PHA
	TYA
	RTS
}

void sub_d8c4()
{
	PHA
	TXA
	PHA
	TYA
	PHA
	TSX
	JSR $e3ae
	LDA #$0c
	JSR $ffab
	STA $0101,X
	TYA
	EOR #$ff
	CLC
	ADC #$09
	STA $0103,X
	PLA
	TAY
	PLA
	TAX
	PLA
	RTS
}

void sub_d8f9()
{
	PHA
	TXA
	PHA
	TYA
	PHA
	TSX
	LDA $0103,X
	ASL A
	ASL A
	ASL A
	ASL A
	SEC
	SBC $00e4
	CLC
	ADC #$30
	STA $0103,X
	LDA $0101,X
	ASL A
	ASL A
	ASL A
	ASL A
	SEC
	SBC $00e5
	CLC
	ADC #$2f
	STA $0101,X
	PLA
	TAY
	PLA
	TAX
	PLA
	RTS
}

void sub_d928()
{
	LDX #$10
	LDA #$c1
	LDY #$03
	JSR $f1a0
	LDX #$18
	LDA #$c1
	LDY #$03
	JSR $f1a0
	LDX #$00
	LDA #$d0
	LDY #$c0
	STA $0380,X
	TYA
	STA $0382,X
	JSR $d9a8
	LDX #$01
	LDA #$e0
	LDY #$c0
	STA $0380,X
	TYA
	STA $0382,X
	JMP $d9a8
Ld9a8:
	PHA
	TXA
	PHA
	TYA
	PHA
	LDA $0382,X
	AND #$f0
	CLC
	ADC #$08
	TAY
	LDA $0380,X
	AND #$f0
	CLC
	ADC #$08
	BIT $f0a0
	PHA
	LDA $d9d0,X
	TAX
	PLA
	JSR $f1bb
	PLA
	TAY
	PLA
	TAX
	PLA
	RTS
}

void sub_d99e()
{
	PHA
	TXA
	PHA
	TYA
	PHA
	JMP $d9bf
Ld9bf:
	LDY #$f0
	PHA
	LDA $d9d0,X
	TAX
	PLA
	JSR $f1bb
	PLA
	TAY
	PLA
	TAX
	PLA
	RTS
}

void sub_d9a8()
{
	PHA
	TXA
	PHA
	TYA
	PHA
	LDA $0382,X
	AND #$f0
	CLC
	ADC #$08
	TAY
	LDA $0380,X
	AND #$f0
	CLC
	ADC #$08
	BIT $f0a0
	PHA
	LDA $d9d0,X
	TAX
	PLA
	JSR $f1bb
	PLA
	TAY
	PLA
	TAX
	PLA
	RTS
}

void sub_d9d3()
{
	TXA
	PHA
	TYA
	PHA
	LDA $0000,Y
	TAY
	LDA $e24d,Y
	TAY
	LDA $da02,X
	TAX
	LDA $da29,Y
	LDY #$01
	JSR $da05
	PLA
	TAY
	PLA
	TAX
	JSR $d8c4
	JSR $d8f9
	BIT $f0a0
	PHA
	LDA $da02,X
	TAX
	PLA
	JSR $da18
	RTS
}

void sub_d9f6()
{
	LDY #$f0
	PHA
	LDA $da02,X
	TAX
	PLA
	JSR $da18
	RTS
}

void sub_da05()
{
	CLC
	STA $0201,X
	ADC #$02
	STA $0205,X
	TYA
	STA $0202,X
	STA $0206,X
	RTS
}

void sub_da18()
{
	CLC
	STA $0203,X
	ADC #$08
	STA $0207,X
	TYA
	STA $0200,X
	STA $0204,X
	RTS
}

void sub_da71()
{
	LDX #$00
	LDY #$26
Lda75:
	LDA $dade,X
	EOR #$e7
	STA $06ff,Y
	INX
	DEY
	BNE $da75
	LDY #$08
	LDA #$fa
	STA $06ff,Y
	LDA #$00
	STA $06fe,Y
	LDY #$11
	LDA #$f7
	STA $06ff,Y
	LDA #$89
	STA $06fe,Y
	LDY #$14
	LDA #$f6
	STA $06ff,Y
	LDA #$ad
	STA $06fe,Y
	LDY #$26
	LDA #$fa
	STA $06ff,Y
	LDA #$31
	STA $06fe,Y
	LDA $044f
	EOR $0454
	NOP
	LDA #$c6
	STA $044e
	EOR $ffe1
	TAY
	LDA $042f
	EOR $0436
	NOP
	LDA #$07
	STA $0427
	EOR $ffdd
	BNE $dad9
	TYA
	BNE $dad9
	CLC
	RTS
Ldad9:
	JSR $dadd
	CLC
	RTS
}

void sub_dadd()
{
	RTS
}

void sub_db06()
{
	LDA $2002
	LDY #$00
	LDA #$3f
	STA $2006
	STY $2006
Ldb13:
	LDA $ba60,Y
	STA $2007
	INY
	CPY #$20
	BNE $db13
	RTS
}

void sub_db20()
{
	LDA #$00
	LDY #$f0
	BIT $3aa0
	ASL A
	TAX
	LDA $db3d,X
	STA $00d8
	LDA $db3e,X
	STA $00d9
	LDA #$c0
	LDX #$cc
	JSR $f61d
	RTS
}

void sub_db25()
{
	LDY #$3a
	ASL A
	TAX
	LDA $db3d,X
	STA $00d8
	LDA $db3e,X
	STA $00d9
	LDA #$c0
	LDX #$cc
	JSR $f61d
	RTS
}

void sub_dba8()
{
	LDY #$f0
	BIT $77a0
	LDA #$00
	JSR $dbbe
	LDA #$01
	JSR $dbbe
	LDA #$02
	JSR $dbbe
	LDA #$03
	PHA
	TXA
	PHA
	TYA
	PHA
	TSX
	LDA $0103,X
	ASL A
	TAX
	LDA $dbe7,X
	STA $00d8
	LDA $dbe8,X
	STA $00d9
	LDA $dbef,X
	PHA
	LDA $dbf0,X
	TAX
	PLA
	JSR $f61d
	PLA
	TAY
	PLA
	TAX
	PLA
	RTS
}

void sub_dbab()
{
	LDY #$77
	LDA #$00
	JSR $dbbe
	LDA #$01
	JSR $dbbe
	LDA #$02
	JSR $dbbe
	LDA #$03
	PHA
	TXA
	PHA
	TYA
	PHA
	TSX
	LDA $0103,X
	ASL A
	TAX
	LDA $dbe7,X
	STA $00d8
	LDA $dbe8,X
	STA $00d9
	LDA $dbef,X
	PHA
	LDA $dbf0,X
	TAX
	PLA
	JSR $f61d
	PLA
	TAY
	PLA
	TAX
	PLA
	RTS
}

void sub_dbbe()
{
	PHA
	TXA
	PHA
	TYA
	PHA
	TSX
	LDA $0103,X
	ASL A
	TAX
	LDA $dbe7,X
	STA $00d8
	LDA $dbe8,X
	STA $00d9
	LDA $dbef,X
	PHA
	LDA $dbf0,X
	TAX
	PLA
	JSR $f61d
	PLA
	TAY
	PLA
	TAX
	PLA
	RTS
}

void sub_dc1b()
{
	LDA $b8
	LSR A
	LSR A
	LSR A
	JSR $db25
	JSR $dbab
	JSR $f890
	JSR $f876
	JSR $db06
	LDA #$6a
	STA $0092
	LDA #$dc
	STA $0093
	LDA #$20
	STA $2006
	LDY #$00
	STY $2006
	LDX #$04
Ldc45:
	LDA ($92),Y
	STA $2007
	INY
	BNE $dc45
	INC $0093
	DEX
	BNE $dc45
	JSR $f881
	JSR $f89b
	RTS
}

void sub_e06a()
{
	LDX #$ff
	LDA #$b7
	JSR $d862
	LDA #$3c
	STA $045d
	LDX #$00
	LDA #$53
	JSR $d862
	LDA #$25
	STA $0446
	EOR $045d
	EOR #$66
	RTS
}

void sub_e0a9()
{
	LDY #$00
Le0ab:
	LDX #$0a
Le0ad:
	JSR $e0fa
	INY
	DEX
	BNE $e0ad
	INY
	INY
	CPY #$6c
	BNE $e0ab
	RTS
}

void sub_e0bc()
{
	JSR $e0d7
	JSR $e0e5
	LDY #$10
Le0c4:
	LDA $e1ed,Y
	STA $0084,Y
	BMI $e0cf
	TAX
	STY $00,X
Le0cf:
	INY
	CPY #$30
	BNE $e0c4
	RTS
}

void sub_e0d7()
{
	LDY #$e6
	LDA #$ff
Le0db:
	STA $0000,Y
	INY
	CPY #$84
	BNE $e0db
	RTS
}

void sub_e0e5()
{
	LDY #$00
	LDA #$00
Le0e9:
	LDX #$0a
Le0eb:
	STA $0000,Y
	INY
	DEX
	BNE $e0eb
	INY
	INY
	CPY #$6c
	BNE $e0e9
	RTS
}

void sub_e0fa()
{
	PHA
	TXA
	PHA
	TYA
	PHA
	LDX $00,Y
	BNE $e110
	JSR $e3ae
	LDA $e27d,Y
	JSR $e3ae
	JMP $e113
Le110:
	LDA $e24d,X
Le113:
	JSR $e124
	PLA
	TAY
	PLA
	TAX
	PLA
	RTS
}

void sub_e124()
{
	PHA
	TXA
	PHA
	TYA
	PHA
	JSR $fa00
	JSR $e1b5
	TAY
	LDA #$20
	JSR $f789
	LDA #$02
	JSR $f776
	TSX
	LDA $0103,X
	ASL A
	ASL A
	TAX
	LDA $e2e9,X
	JSR $f776
	LDA $e2eb,X
	JSR $f776
	TSX
	LDA $0101,X
	TAY
	JSR $e1b5
	TAY
	INY
	LDA #$20
	JSR $f789
	LDA #$02
	JSR $f776
	TSX
	LDA $0103,X
	ASL A
	ASL A
	TAX
	LDA $e2ea,X
	JSR $f776
	LDA $e2ec,X
	JSR $f776
	JSR $fa31
	PLA
	TAY
	PLA
	TAX
	PLA
	RTS
}

void sub_e1b5()
{
	PHA
	TXA
	PHA
	TYA
	PHA
	JSR $e3ae
	TSX
	LDA #$0c
	JSR $ffab
	ASL A
	CLC
	ADC #$06
	STA $0103,X
	TYA
	EOR #$ff
	CLC
	ADC #$09
	ASL A
	CLC
	ADC #$06
	STA $0102,X
	PLA
	TAY
	PLA
	TAX
	PLA
	RTS
}

void sub_e3ae()
{
	PHA
	CPY #$6a
	BCS $e3c7
	LDA $b4
	AND #$01
	BEQ $e3bd
	LDA $e433,Y
	TAY
Le3bd:
	LDA $b4
	AND #$02
	BEQ $e3c7
	LDA $e3c9,Y
	TAY
Le3c7:
	PLA
	RTS
}

void sub_e49e()
{
	SEC
	LDX $c1
	BMI $e4ec
	LDX $c0
	BMI $e4ec
	LDA $00,X
	BEQ $e4ec
	AND #$30
	LDY $c1
	AND $0000,Y
	BNE $e4ec
	JSR $8049
	SEC
	BNE $e4ec
	JSR $e645
	JSR $e60f
	LDA #$01
	JSR $e883
	LDY $c0
	JSR $e0fa
	LDY $c0
	LDX $c1
	LDA $00,X
	JSR $e6a3
	LDY $c1
	JSR $e0fa
	LDY $c1
	LDX #$00
	JSR $d9d3
	INC $0388
	JSR $e80a
	JSR $bdf7
	JSR $bbcd
	CLC
Le4ec:
	RTS
}

void sub_e537()
{
	PHA
	TXA
	PHA
	TYA
	PHA
	TSX
	LDA $0103,X
	TAY
	LDA $0102,X
	TAX
	TYA
	JSR $f77b
	PLA
	TAY
	PLA
	TAX
	PLA
	RTS
}

void sub_e550()
{
	LDA $b4
	ORA #$80
	STA $b4
Le556:
	LDA $b4
	BMI $e556
	LDA $04b2
	STA $c0
	LDA $04c2
	STA $c1
	LDA $04d2
	STA $c3
	RTS
}

void sub_e56c()
{
	LDA $b4
	BMI $e572
	RTS
Le572:
	LDA $0388
	ROL A
	ROL A
	ROL A
	AND #$03
	ORA #$28
	STA $2006
	LDA $0388
	ASL A
	ASL A
	STA $2006
	LDA $2007
	LDA $2007
	STA $04b2
	LDA $2007
	STA $04c2
	LDA $2007
	STA $04d2
	LDA $2007
	STA $c2
	LDA $0388
	SEC
	SBC #$01
	ROL A
	ROL A
	ROL A
	AND #$03
	ORA #$28
	STA $2006
	LDA $0388
	SEC
	SBC #$01
	ASL A
	ASL A
	STA $2006
	LDA $2007
	LDA $2007
	STA $04b1
	LDA $2007
	STA $04c1
	LDA $2007
	STA $04d1
	LDA $2007
	LDA $0388
	SEC
	SBC #$02
	ROL A
	ROL A
	ROL A
	AND #$03
	ORA #$28
	STA $2006
	LDA $0388
	SEC
	SBC #$02
	ASL A
	ASL A
	STA $2006
	LDA $2007
	LDA $2007
	STA $04b0
	LDA $2007
	STA $04c0
	LDA $2007
	STA $04d0
	LDA $2007
	LDA $b4
	AND #$7f
	STA $b4
	RTS
}

void sub_e60f()
{
	JSR $fa00
	LDA $0388
	ROL A
	ROL A
	ROL A
	AND #$03
	ORA #$28
	JSR $fa19
	LDA $0388
	ASL A
	ASL A
	JSR $fa19
	LDA #$04
	JSR $fa19
	LDA $c0
	JSR $fa19
	LDA $c1
	JSR $fa19
	LDA $c3
	JSR $fa19
	LDA $c2
	JSR $fa19
	JSR $fa31
	RTS
}

void sub_e645()
{
	LDA $c7
	EOR #$30
	STA $c7
	LDY $c1
	LDA $0000,Y
	STA $c3
	TAX
	LDA #$ff
	STA $84,X
	LDX $c0
	LDA $00,X
	STA $0000,Y
	STA $c2
	TAX
	STY $84,X
	LDY $c0
	LDX #$00
	STX $00,Y
	RTS
}

void sub_e688()
{
	goto Le688;
Lbf0c:
	EOR #$b1
	EOR #$ee
	EOR #$da
	STA $0447
	EOR #$b9
	ASL A
	BCC $bf1c
	EOR #$f0
Lbf1c:
	EOR #$83
	ASL A
	BCC $bf23
	EOR #$04
Lbf23:
	EOR #$48
	EOR #$5c
	EOR #$9d
	CLC
	ADC #$e1
	JMP $e1a3
Ldc5b:
	CLC
	ADC #$1d
	ASL A
	BCS $dc63
	ADC #$d7
Ldc63:
	CLC
	ADC #$c1
	JMP $f8fb
Le1a3:
	CLC
	ADC #$9b
	CLC
	ADC #$86
	ASL A
	BCS $e1ae
	ADC #$0f
Le1ae:
	STA $045e
	JMP $dc5b
Le688:
	LDA #$86
	EOR #$12
	EOR #$6a
	JMP $e692
Le692:
	EOR #$b8
	EOR #$7e
	EOR #$1d
	EOR #$5e
	ASL A
	BCC $e69f
	EOR #$70
Le69f:
	JMP $bf0c
Lf8fb:
	EOR #$f8
	STA $d1
	JMP $f903
Lf903:
	LDA $0447
	EOR #$b8
	STA $d0
	JMP ($00d0)
}

void sub_e6a3()
{
	PHA
	TXA
	PHA
	TYA
	PHA
	TSX
	LDA $0103,X
	TAY
	LDA $e24d,Y
	STA $0370
	LDA $0102,X
	TAY
	JSR $e3ae
	TYA
	STA $0102,X
	LDA $0101,X
	TAY
	JSR $e3ae
	TYA
	SEC
	SBC $0102,X
	EOR #$ff
	CLC
	ADC #$01
	TAY
	LDA $e709,Y
	AND #$0f
	STA $0371
	LDA #$01
	STA $0372
	LDA $e709,Y
	AND #$f0
	LSR A
	STA $0373
	LDY $0101,X
	JSR $d8c4
	JSR $d8f9
	STA $0374
	TYA
	STA $0375
	LDA #$01
	STA $0376
	STA $0377
Le6fe:
	LDA $0373
	BNE $e6fe
	PLA
	TAY
	PLA
	TAX
	PLA
	RTS
}

void sub_e80a()
{
Le80a:
	JSR $bde5
	LDA $c3
	BEQ $e816
	LDA #$04
	JSR $e883
Le816:
	LDA $c7
	AND #$30
	TAX
	LDA $84,X
	BMI $e84b
	JSR $8701
	LDA $0500
	BEQ $e84b
	LDA $c7
	AND #$30
	TAX
	JSR $8555
	BCC $e84a
	LDA #$00
	JSR $e883
	JSR $bd92
	LDA #$13
	CLC
	ADC $0388
	CMP #$77
	BCC $e84a
	JSR $da71
	BCS $e80a
	RTS
Le84a:
	RTS
Le84b:
	LDA $c7
	AND #$f3
	STA $c7
	LDA $c7
	AND #$30
	LSR A
	LSR A
	ORA $c7
	STA $c7
	LDA #$03
	JSR $e883
	JSR $bdbb
	RTS
}

void sub_e883()
{
	PHA
	TXA
	PHA
	TYA
	PHA
	TSX
	LDA $0103,X
	ASL A
	ASL A
	TAY
	LDX #$04
	LDA $e8af,Y
	STA $4000,X
	LDA $e8b0,Y
	STA $4001,X
	LDA $e8b1,Y
	STA $4002,X
	LDA $e8b2,Y
	STA $4003,X
	PLA
	TAY
	PLA
	TAX
	PLA
	RTS
}

void sub_e8cb()
{
	LDA #$05
	STA $008c
	LDA #$00
	STA $008e
	LDY $008f
	LDX #$00
Le8da:
	LDA $ead5,Y
	STA $0360,X
	INY
	INX
	CPX #$10
	BNE $e8da
	LDA #$00
	STA $008d
	STA $0362
	STA $0363
	STA $0366
	STA $0367
	STA $036a
	STA $036b
	STA $036e
	STA $036f
	RTS
}

void sub_e90b()
{
	LDY $0362
	BNE $e913
	JSR $e8cb
Le913:
	LDA $008d
	BNE $e92f
	LDA $008c
	STA $008d
	LDX #$04
	LDX #$08
	JSR $e93f
	LDX #$0c
	JSR $e93f
	LDX #$00
	JSR $e93f
Le92f:
	DEC $008d
	LDY $0362
	DEY
	LDA ($8a),Y
	BNE $e93d
	STA $0362
Le93d:
	RTS
}

void sub_e93f()
{
	TXA
	CLC
	ADC $008f
	TAY
	LDA $ea95,Y
	STA $008a
	LDA $ea96,Y
	STA $008b
	LDA $ea97,Y
	STA $0088
	LDA $ea98,Y
	STA $0089
	LDA $0363,X
	BNE $e984
	LDY $0362,X
	INC $0362,X
	LDA ($8a),Y
	STA $0363,X
	LDA ($88),Y
	BEQ $e980
	CPX #$0c
	BEQ $e980
	CLC
	ADC $008e
	CPX #$08
	BNE $e980
	CLC
	ADC #$f4
Le980:
	TAY
	JSR $e9d6
Le984:
	DEC $0363,X
	RTS
}

void sub_e9d6()
{
	PHA
	LDA $0360,X
	STA $4000,X
	LDA $0361,X
	STA $4001,X
	CPX #$0c
	BEQ $e9ff
	LDA $ea0b,Y
	STA $4002,X
	LDA $ea70,Y
	CPY #$25
	BCC $e9f6
	LDA #$00
Le9f6:
	ORA #$c0
	STA $4003,X
	PLA
	RTS
Le9ff:
	TYA
	STA $4002,X
	LDA #$00
	STA $4003,X
	PLA
	RTS
}

void sub_f119()
{
	RTS
}

void sub_f1a0()
{
	STA $0201,X
	CLC
	ADC #$02
	STA $0205,X
	TYA
	STA $0202,X
	STA $0206,X
	RTS
}

void sub_f1bb()
{
	STA $0203,X
	CLC
	ADC #$08
	STA $0207,X
	TYA
	STA $0200,X
	STA $0204,X
	RTS
}

void sub_f2c2()
{
	LDA $ba
	BEQ $f2d0
	LDA $b8
	CMP #$18
	BCS $f2d0
	LDA #$01
	BNE $f2d2
Lf2d0:
	LDA #$00
Lf2d2:
	RTS
}

void sub_f61d()
{
	PHA
	TXA
	PHA
	TYA
	PHA
	PHA
	PHA
	PHA
	PHA
	PHA
	TSX
	LDA #$03
	STA $0101,X
	LDY #$02
	LDA ($d8),Y
	STA $0104,X
	LDY #$01
	LDA ($d8),Y
	STA $0102,X
Lf63b:
	LDA $0107,X
	PHA
	LDY #$00
	LDA ($d8),Y
	STA $0103,X
Lf646:
	LDY $0101,X
	LDA ($d8),Y
	STA $0105,X
	JSR $f690
	LDA $0108,X
	CLC
	ADC #$04
	STA $0108,X
	INC $0101,X
	LDA $0107,X
	CLC
	ADC #$08
	STA $0107,X
	DEC $0103,X
	BNE $f646
	LDA $0106,X
	CMP #$f0
	BCS $f675
	CLC
	ADC #$10
Lf675:
	STA $0106,X
	PLA
	STA $0107,X
	DEC $0102,X
	BNE $f63b
	PLA
	PLA
	PLA
	PLA
	PLA
	PLA
	TAY
	PLA
	TAX
	PLA
	RTS
}

void sub_f690()
{
	LDY $0108,X
	LDA $0105,X
	STA $0201,Y
	LDA $0104,X
	STA $0202,Y
	LDA $0107,X
	STA $0203,Y
	LDA $0106,X
	STA $0200,Y
	RTS
}

void sub_f6ad()
{
	PHA
	TXA
	PHA
	TYA
	PHA
	TSX
	LDA $93
	PHA
	LDA $92
	PHA
	LDA $0105,X
	STA $93
	LDA $0104,X
	STA $92
	LDY #$01
	TXA
	PHA
	LDA ($92),Y
	JSR $f776
	TAX
Lf6cd:
	INY
	LDA ($92),Y
	JSR $f776
	DEX
	BNE $f6cd
	PLA
	TAX
	TYA
	CLC
	ADC $92
	STA $0104,X
	LDA #$00
	ADC $93
	STA $0105,X
	PLA
	STA $92
	PLA
	STA $93
	PLA
	TAY
	PLA
	TAX
	PLA
	RTS
}

void sub_f6f3()
{
	PHA
	PHA
	TXA
	PHA
	TYA
	PHA
	TSX
	LDY #$04
Lf6fc:
	LDA #$00
	STA $0104,X
Lf701:
	LDA $0103,X
	SEC
	SBC $f744,Y
	STA $0103,X
	LDA $0102,X
	SBC $f748,Y
	BCC $f71e
	STA $0102,X
	INC $0104,X
	JMP $f701
Lf71e:
	LDA $0103,X
	ADC $f744,Y
	STA $0103,X
	TYA
	CMP $0101,X
	BCS $f735
	LDA $0104,X
	ORA #$30
	JSR $f776
Lf735:
	DEY
	BNE $f6fc
	LDA $0103,X
	ORA #$30
	JSR $f776
	PLA
	PLA
	PLA
	PLA
	RTS
}

void sub_f776()
{
	JMP $fa19
Lfa19:
	PHA
	TXA
	PHA
	TYA
	PHA
	TSX
	LDA $0103,X
	LDY $db
	STA $0300,Y
	INC $db
	PLA
	TAY
	PLA
	TAX
	PLA
	RTS
}

void sub_f77b()
{
	TAY
	LDA #$7f
	EOR #$78
	PHA
	LDA #$c3
	EOR #$9c
	PHA
	TYA
	RTS
}

void sub_f789()
{
	PHA
	TXA
	PHA
	TYA
	PHA
	TSX
	LDA $0101,X
	LSR A
	LSR A
	LSR A
	ORA $0103,X
	JSR $fa19
	LDA $0101,X
	ASL A
	ASL A
	ASL A
	ASL A
	ASL A
	ORA $0102,X
	JSR $fa19
	PLA
	TAY
	PLA
	TAX
	PLA
	RTS
}

void sub_f876()
{
	LDA $2002
	LDA $e2
	AND #$7f
	JMP $f888
Lf888:
	STA $e2
	STA $2000
	RTS
}

void sub_f881()
{
	LDA $2002
	LDA $e2
	ORA #$80
	STA $e2
	STA $2000
	RTS
}

void sub_f888()
{
	STA $e2
	STA $2000
	RTS
}

void sub_f890()
{
	LDA $2002
	LDA $e3
	AND #$e1
	JMP $f8a2
Lf8a2:
	STA $e3
	STA $2001
	RTS
}

void sub_f89b()
{
	LDA $2002
	LDA $e3
	ORA #$1e
	STA $e3
	STA $2001
	RTS
}

void sub_f8a2()
{
	STA $e3
	STA $2001
	RTS
}

void sub_f8aa()
{
	PHA
	LDA $e4
	STA $2005
	LDA $e5
	STA $2005
	PLA
	RTS
}

void sub_f8b8()
{
	LDA #$ff
	LDX #$00
Lf8bc:
	STA $0200,X
	INX
	BNE $f8bc
	RTS
}

void sub_f8c5()
{
	LDX #$24
	LDA #$20
	JSR $f8de
	LDX #$28
	LDA #$20
	JSR $f8de
	LDX #$2c
	LDA #$20
	JSR $f8de
	LDX #$20
	LDA #$20
	STX $2006
	LDX #$00
	STX $2006
	LDX #$0f
	BNE $f8eb
Lf8ea:
	TXA
Lf8eb:
	LDY #$40
Lf8ed:
	STA $2007
	DEY
	BNE $f8ed
	DEX
	BEQ $f8ea
	BPL $f8eb
	RTS
}

void sub_f8da()
{
	LDX #$20
	LDA #$20
	STX $2006
	LDX #$00
	STX $2006
	LDX #$0f
	BNE $f8eb
Lf8ea:
	TXA
Lf8eb:
	LDY #$40
Lf8ed:
	STA $2007
	DEY
	BNE $f8ed
	DEX
	BEQ $f8ea
	BPL $f8eb
	RTS
}

void sub_f8de()
{
	STX $2006
	LDX #$00
	STX $2006
	LDX #$0f
	BNE $f8eb
Lf8ea:
	TXA
Lf8eb:
	LDY #$40
Lf8ed:
	STA $2007
	DEY
	BNE $f8ed
	DEX
	BEQ $f8ea
	BPL $f8eb
	RTS
}

void sub_f90e()
{
	LDY #$00
	LDA #$3f
	STA $2006
	STY $2006
Lf918:
	LDA $f927,Y
	STA $2007
	INY
	CPY #$20
	BNE $f918
	JSR $e688
	RTS
}

void sub_f985()
{
	LDY #$00
	LDA #$3b
	INC $bc
	CMP $bc
	BCS $f9ab
	STY $bc
	INC $bd
	CMP $bd
	BCS $f9ab
	STY $bd
	INC $be
	CMP $be
	BCS $f9ab
	STY $be
	INC $bf
	LDA $bf
	CMP #$17
	BCC $f9ab
	STY $bf
Lf9ab:
	RTS
}

void sub_f9d5()
{
	LDX #$01
	STX $4016
	LDY #$00
	STY $4016
Lf9df:
	STY $dd
	LDY #$08
Lf9e3:
	LDA $4016,X
	AND #$03
	CMP #$01
	ROL $dd
	DEY
	BNE $f9e3
	LDA $de,X
	EOR #$ff
	AND $dd
	STA $e0,X
	LDA $dd
	STA $de,X
	DEX
	BPL $f9df
	RTS
}

void sub_fa00()
{
	PHA
	LDA #$ff
	STA $dc
Lfa05:
	LDA $da
	CMP #$40
	BCS $fa05
	LDA $da
	BNE $fa11
	STA $db
Lfa11:
	LDA #$00
	STA $da
	PLA
	RTS
}

void sub_fa19()
{
	PHA
	TXA
	PHA
	TYA
	PHA
	TSX
	LDA $0103,X
	LDY $db
	STA $0300,Y
	INC $db
	PLA
	TAY
	PLA
	TAX
	PLA
	RTS
}

void sub_fa31()
{
	PHA
	LDA $db
	STA $da
	LDA #$00
	STA $dc
	PLA
	RTS
}

void sub_fa3f()
{
	LDA $da
	BEQ $faa0
	LDA $2002
	LDY #$ff
Lfa48:
	INY
	CPY $da
	BCS $faa0
	LDA $0300,Y
	STA $2006
	INY
	LDA $0300,Y
	STA $2006
	INY
	LDA $0300,Y
	CMP #$3f
	BCS $fa77
	LDA $0300,Y
	AND #$3f
	TAX
Lfa68:
	INY
	LDA $0300,Y
	STA $2007
	DEX
	BEQ $fa48
	JMP $fa68
Lfa77:
	LDA $2007
	LDA $2007
	PHA
	DEY
	DEY
	LDA $0300,Y
	STA $2006
	INY
	LDA $0300,Y
	STA $2006
	INY
	PLA
	AND $0300,Y
	INY
	ORA $0300,Y
	STA $2007
	JMP $fa48
Lfaa0:
	LDA #$00
	STA $da
	RTS
}

void sub_ff2c()
{
	PHA
	LDA #$00
	STA $4101
	LDA $ff4d,X
	STA $4102
	LDA #$00
	STA $4103
	STA $4100
	LDA #$ff
	STA $4103
	LDA $ff55,X
	NOP
	NOP
	NOP
	PLA
	RTS
}

void sub_ffab()
{
	STA $90
	LDA #$00
	STA $91
	TYA
	LDY $90
	BEQ $ffcc
	BMI $ffbc
Lffb8:
	ASL $90
	BPL $ffb8
Lffbc:
	CMP $90
	BCC $ffc2
	SBC $90
Lffc2:
	ROL $91
	LSR $90
	CPY $90
	BCC $ffbc
	BEQ $ffbc
Lffcc:
	LDY $91
	RTS
}

void sub_ffd2()
{
Lffd2:
	LDX #$15
Lffd4:
	DEX
	BNE $ffd4
	SEC
	SBC #$01
	BNE $ffd2
	RTS
}

