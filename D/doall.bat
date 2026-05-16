rem   *** validation ***
call scripts\run-validator-tests.bat
call scripts\run-checker-tests.bat

rem    *** tests ***
md tests
call scripts\gen-input-via-stdout.bat "files\gen.exe 12 20 --tree=prufer --order=shuffle --color=mixed --query=mixed --seed=19260817" "tests\02" 2
call scripts\gen-input-via-stdout.bat "files\gen.exe 1000 1000 --tree=prufer --order=shuffle --color=mixed --query=mixed --seed=2" "tests\03" 3
call scripts\gen-input-via-stdout.bat "files\gen.exe 100000 300000 --tree=prufer --order=shuffle --color=mixed --query=random --seed=3" "tests\04" 4
call scripts\gen-input-via-stdout.bat "files\gen.exe 100000 100000 --tree=prufer --order=shuffle --color=mixed --query=point --seed=4" "tests\05" 5
call scripts\gen-input-via-stdout.bat "files\gen.exe 100000 100000 --tree=prufer --order=shuffle --color=mixed --query=sqrt --seed=5" "tests\06" 6
call scripts\gen-input-via-stdout.bat "files\gen.exe 100000 300000 --tree=prufer --order=shuffle --color=mixed --query=full --seed=6" "tests\07" 7
call scripts\gen-input-via-stdout.bat "files\gen.exe 100000 100000 --tree=prufer --order=shuffle --color=same --query=mixed --seed=7" "tests\08" 8
call scripts\gen-input-via-stdout.bat "files\gen.exe 100000 300000 --tree=prufer --order=shuffle --color=few --query=mixed --seed=8" "tests\09" 9
call scripts\gen-input-via-stdout.bat "files\gen.exe 100000 300000 --tree=prufer --order=shuffle --color=medium --query=mixed --seed=9" "tests\10" 10
call scripts\gen-input-via-stdout.bat "files\gen.exe 100000 300000 --tree=prufer --order=shuffle --color=random --query=mixed --seed=10" "tests\11" 11
call scripts\gen-input-via-stdout.bat "files\gen.exe 100000 100000 --tree=prufer --order=shuffle --color=many --query=mixed --seed=11" "tests\12" 12
call scripts\gen-input-via-stdout.bat "files\gen.exe 100000 300000 --tree=prufer --order=shuffle --color=mixed --query=mixed --seed=12" "tests\13" 13
call scripts\gen-input-via-stdout.bat "files\gen.exe 100000 300000 --tree=parent --order=shuffle --color=mixed --query=random --seed=13" "tests\14" 14
call scripts\gen-input-via-stdout.bat "files\gen.exe 100000 300000 --tree=parent --order=shuffle --color=mixed --query=point --seed=14" "tests\15" 15
call scripts\gen-input-via-stdout.bat "files\gen.exe 100000 300000 --tree=parent --order=shuffle --color=mixed --query=sqrt --seed=15" "tests\16" 16
call scripts\gen-input-via-stdout.bat "files\gen.exe 100000 300000 --tree=parent --order=shuffle --color=mixed --query=full --seed=16" "tests\17" 17
call scripts\gen-input-via-stdout.bat "files\gen.exe 100000 300000 --tree=parent --order=shuffle --color=same --query=mixed --seed=17" "tests\18" 18
call scripts\gen-input-via-stdout.bat "files\gen.exe 100000 300000 --tree=parent --order=shuffle --color=few --query=mixed --seed=18" "tests\19" 19
call scripts\gen-input-via-stdout.bat "files\gen.exe 100000 300000 --tree=parent --order=shuffle --color=medium --query=mixed --seed=19" "tests\20" 20
call scripts\gen-input-via-stdout.bat "files\gen.exe 100000 300000 --tree=parent --order=shuffle --color=random --query=mixed --seed=20" "tests\21" 21
call scripts\gen-input-via-stdout.bat "files\gen.exe 100000 300000 --tree=parent --order=shuffle --color=many --query=mixed --seed=21" "tests\22" 22
call scripts\gen-input-via-stdout.bat "files\gen.exe 100000 300000 --tree=parent --order=shuffle --color=mixed --query=mixed --seed=22" "tests\23" 23
call scripts\gen-input-via-stdout.bat "files\gen.exe 100000 300000 --tree=chain --order=shuffle --color=mixed --query=random --seed=23" "tests\24" 24
call scripts\gen-input-via-stdout.bat "files\gen.exe 100000 100000 --tree=chain --order=shuffle --color=mixed --query=point --seed=24" "tests\25" 25
call scripts\gen-input-via-stdout.bat "files\gen.exe 100000 100000 --tree=chain --order=shuffle --color=mixed --query=sqrt --seed=25" "tests\26" 26
call scripts\gen-input-via-stdout.bat "files\gen.exe 100000 300000 --tree=chain --order=shuffle --color=mixed --query=full --seed=26" "tests\27" 27
call scripts\gen-input-via-stdout.bat "files\gen.exe 100000 100000 --tree=chain --order=shuffle --color=same --query=mixed --seed=27" "tests\28" 28
call scripts\gen-input-via-stdout.bat "files\gen.exe 100000 300000 --tree=chain --order=shuffle --color=few --query=mixed --seed=28" "tests\29" 29
call scripts\gen-input-via-stdout.bat "files\gen.exe 100000 300000 --tree=chain --order=shuffle --color=medium --query=mixed --seed=29" "tests\30" 30
call scripts\gen-input-via-stdout.bat "files\gen.exe 100000 300000 --tree=chain --order=shuffle --color=random --query=mixed --seed=30" "tests\31" 31
call scripts\gen-input-via-stdout.bat "files\gen.exe 100000 100000 --tree=chain --order=shuffle --color=many --query=mixed --seed=31" "tests\32" 32
call scripts\gen-input-via-stdout.bat "files\gen.exe 100000 300000 --tree=chain --order=shuffle --color=mixed --query=mixed --seed=32" "tests\33" 33
call scripts\gen-input-via-stdout.bat "files\gen.exe 100000 300000 --tree=chain --order=chain_heavy --color=mixed --query=random --seed=33" "tests\34" 34
call scripts\gen-input-via-stdout.bat "files\gen.exe 100000 100000 --tree=chain --order=chain_heavy --color=mixed --query=point --seed=34" "tests\35" 35
call scripts\gen-input-via-stdout.bat "files\gen.exe 100000 100000 --tree=chain --order=chain_heavy --color=mixed --query=sqrt --seed=35" "tests\36" 36
call scripts\gen-input-via-stdout.bat "files\gen.exe 100000 300000 --tree=chain --order=chain_heavy --color=mixed --query=full --seed=36" "tests\37" 37
call scripts\gen-input-via-stdout.bat "files\gen.exe 100000 100000 --tree=chain --order=chain_heavy --color=same --query=mixed --seed=37" "tests\38" 38
call scripts\gen-input-via-stdout.bat "files\gen.exe 100000 300000 --tree=chain --order=chain_heavy --color=few --query=mixed --seed=38" "tests\39" 39
call scripts\gen-input-via-stdout.bat "files\gen.exe 100000 300000 --tree=chain --order=chain_heavy --color=medium --query=mixed --seed=39" "tests\40" 40
call scripts\gen-input-via-stdout.bat "files\gen.exe 100000 300000 --tree=chain --order=chain_heavy --color=random --query=mixed --seed=40" "tests\41" 41
call scripts\gen-input-via-stdout.bat "files\gen.exe 100000 100000 --tree=chain --order=chain_heavy --color=many --query=mixed --seed=41" "tests\42" 42
call scripts\gen-input-via-stdout.bat "files\gen.exe 100000 300000 --tree=chain --order=chain_heavy --color=mixed --query=mixed --seed=42" "tests\43" 43
call scripts\gen-input-via-stdout.bat "files\gen.exe 100000 300000 --tree=chain --order=odd_even --color=mixed --query=random --seed=43" "tests\44" 44
call scripts\gen-input-via-stdout.bat "files\gen.exe 100000 100000 --tree=chain --order=odd_even --color=mixed --query=point --seed=44" "tests\45" 45
call scripts\gen-input-via-stdout.bat "files\gen.exe 100000 100000 --tree=chain --order=odd_even --color=mixed --query=sqrt --seed=45" "tests\46" 46
call scripts\gen-input-via-stdout.bat "files\gen.exe 100000 300000 --tree=chain --order=odd_even --color=mixed --query=full --seed=46" "tests\47" 47
call scripts\gen-input-via-stdout.bat "files\gen.exe 100000 100000 --tree=chain --order=odd_even --color=same --query=mixed --seed=47" "tests\48" 48
call scripts\gen-input-via-stdout.bat "files\gen.exe 100000 300000 --tree=chain --order=odd_even --color=few --query=mixed --seed=48" "tests\49" 49
call scripts\gen-input-via-stdout.bat "files\gen.exe 100000 300000 --tree=chain --order=odd_even --color=medium --query=mixed --seed=49" "tests\50" 50
call scripts\gen-input-via-stdout.bat "files\gen.exe 100000 300000 --tree=chain --order=odd_even --color=random --query=mixed --seed=50" "tests\51" 51
call scripts\gen-input-via-stdout.bat "files\gen.exe 100000 100000 --tree=chain --order=odd_even --color=many --query=mixed --seed=51" "tests\52" 52
call scripts\gen-input-via-stdout.bat "files\gen.exe 100000 300000 --tree=chain --order=odd_even --color=mixed --query=mixed --seed=52" "tests\53" 53
call scripts\gen-input-via-stdout.bat "files\gen.exe 100000 300000 --tree=star --order=shuffle --color=mixed --query=random --seed=53" "tests\54" 54
call scripts\gen-input-via-stdout.bat "files\gen.exe 100000 100000 --tree=star --order=shuffle --color=mixed --query=point --seed=54" "tests\55" 55
call scripts\gen-input-via-stdout.bat "files\gen.exe 100000 100000 --tree=star --order=shuffle --color=mixed --query=sqrt --seed=55" "tests\56" 56
call scripts\gen-input-via-stdout.bat "files\gen.exe 100000 300000 --tree=star --order=shuffle --color=mixed --query=full --seed=56" "tests\57" 57
call scripts\gen-input-via-stdout.bat "files\gen.exe 100000 100000 --tree=star --order=shuffle --color=same --query=mixed --seed=57" "tests\58" 58
call scripts\gen-input-via-stdout.bat "files\gen.exe 100000 300000 --tree=star --order=shuffle --color=few --query=mixed --seed=58" "tests\59" 59
call scripts\gen-input-via-stdout.bat "files\gen.exe 100000 300000 --tree=star --order=shuffle --color=medium --query=mixed --seed=59" "tests\60" 60
call scripts\gen-input-via-stdout.bat "files\gen.exe 100000 300000 --tree=star --order=shuffle --color=random --query=mixed --seed=60" "tests\61" 61
call scripts\gen-input-via-stdout.bat "files\gen.exe 100000 100000 --tree=star --order=shuffle --color=many --query=mixed --seed=61" "tests\62" 62
call scripts\gen-input-via-stdout.bat "files\gen.exe 100000 300000 --tree=star --order=shuffle --color=mixed --query=mixed --seed=62" "tests\63" 63
call scripts\gen-input-via-stdout.bat "files\gen.exe 100000 300000 --tree=sqrt_binary --order=shuffle --color=mixed --query=random --seed=63" "tests\64" 64
call scripts\gen-input-via-stdout.bat "files\gen.exe 100000 100000 --tree=sqrt_binary --order=shuffle --color=mixed --query=point --seed=64" "tests\65" 65
call scripts\gen-input-via-stdout.bat "files\gen.exe 100000 100000 --tree=sqrt_binary --order=shuffle --color=mixed --query=sqrt --seed=65" "tests\66" 66
call scripts\gen-input-via-stdout.bat "files\gen.exe 100000 300000 --tree=sqrt_binary --order=shuffle --color=mixed --query=full --seed=66" "tests\67" 67
call scripts\gen-input-via-stdout.bat "files\gen.exe 100000 100000 --tree=sqrt_binary --order=shuffle --color=same --query=mixed --seed=67" "tests\68" 68
call scripts\gen-input-via-stdout.bat "files\gen.exe 100000 300000 --tree=sqrt_binary --order=shuffle --color=few --query=mixed --seed=68" "tests\69" 69
call scripts\gen-input-via-stdout.bat "files\gen.exe 100000 300000 --tree=sqrt_binary --order=shuffle --color=medium --query=mixed --seed=69" "tests\70" 70
call scripts\gen-input-via-stdout.bat "files\gen.exe 100000 300000 --tree=sqrt_binary --order=shuffle --color=random --query=mixed --seed=70" "tests\71" 71
call scripts\gen-input-via-stdout.bat "files\gen.exe 100000 100000 --tree=sqrt_binary --order=shuffle --color=many --query=mixed --seed=71" "tests\72" 72
call scripts\gen-input-via-stdout.bat "files\gen.exe 100000 300000 --tree=sqrt_binary --order=shuffle --color=mixed --query=mixed --seed=72" "tests\73" 73
call scripts\gen-input-via-stdout.bat "files\gen.exe 100000 300000 --tree=sqrt_star --order=shuffle --color=mixed --query=random --seed=73" "tests\74" 74
call scripts\gen-input-via-stdout.bat "files\gen.exe 100000 100000 --tree=sqrt_star --order=shuffle --color=mixed --query=point --seed=74" "tests\75" 75
call scripts\gen-input-via-stdout.bat "files\gen.exe 100000 100000 --tree=sqrt_star --order=shuffle --color=mixed --query=sqrt --seed=75" "tests\76" 76
call scripts\gen-input-via-stdout.bat "files\gen.exe 100000 300000 --tree=sqrt_star --order=shuffle --color=mixed --query=full --seed=76" "tests\77" 77
call scripts\gen-input-via-stdout.bat "files\gen.exe 100000 100000 --tree=sqrt_star --order=shuffle --color=same --query=mixed --seed=77" "tests\78" 78
call scripts\gen-input-via-stdout.bat "files\gen.exe 100000 300000 --tree=sqrt_star --order=shuffle --color=few --query=mixed --seed=78" "tests\79" 79
call scripts\gen-input-via-stdout.bat "files\gen.exe 100000 300000 --tree=sqrt_star --order=shuffle --color=medium --query=mixed --seed=79" "tests\80" 80
call scripts\gen-input-via-stdout.bat "files\gen.exe 100000 300000 --tree=sqrt_star --order=shuffle --color=random --query=mixed --seed=80" "tests\81" 81
call scripts\gen-input-via-stdout.bat "files\gen.exe 100000 100000 --tree=sqrt_star --order=shuffle --color=many --query=mixed --seed=81" "tests\82" 82
call scripts\gen-input-via-stdout.bat "files\gen.exe 100000 300000 --tree=sqrt_star --order=shuffle --color=mixed --query=mixed --seed=82" "tests\83" 83
call scripts\gen-input-via-stdout.bat "files\gen.exe 100000 300000 --tree=almost_chain --order=shuffle --color=mixed --query=random --seed=83" "tests\84" 84
call scripts\gen-input-via-stdout.bat "files\gen.exe 100000 100000 --tree=almost_chain --order=shuffle --color=mixed --query=point --seed=84" "tests\85" 85
call scripts\gen-input-via-stdout.bat "files\gen.exe 100000 100000 --tree=almost_chain --order=shuffle --color=mixed --query=sqrt --seed=85" "tests\86" 86
call scripts\gen-input-via-stdout.bat "files\gen.exe 100000 300000 --tree=almost_chain --order=shuffle --color=mixed --query=full --seed=86" "tests\87" 87
call scripts\gen-input-via-stdout.bat "files\gen.exe 100000 100000 --tree=almost_chain --order=shuffle --color=same --query=mixed --seed=87" "tests\88" 88
call scripts\gen-input-via-stdout.bat "files\gen.exe 100000 300000 --tree=almost_chain --order=shuffle --color=few --query=mixed --seed=88" "tests\89" 89
call scripts\gen-input-via-stdout.bat "files\gen.exe 100000 300000 --tree=almost_chain --order=shuffle --color=medium --query=mixed --seed=89" "tests\90" 90
call scripts\gen-input-via-stdout.bat "files\gen.exe 100000 300000 --tree=almost_chain --order=shuffle --color=random --query=mixed --seed=90" "tests\91" 91
call scripts\gen-input-via-stdout.bat "files\gen.exe 100000 100000 --tree=almost_chain --order=shuffle --color=many --query=mixed --seed=91" "tests\92" 92
call scripts\gen-input-via-stdout.bat "files\gen.exe 100000 300000 --tree=almost_chain --order=shuffle --color=mixed --query=mixed --seed=92" "tests\93" 93
call scripts\gen-input-via-stdout.bat "files\gen.exe 100000 300000 --tree=dandelion_top --order=shuffle --color=mixed --query=random --seed=93" "tests\94" 94
call scripts\gen-input-via-stdout.bat "files\gen.exe 100000 100000 --tree=dandelion_top --order=shuffle --color=mixed --query=point --seed=94" "tests\95" 95
call scripts\gen-input-via-stdout.bat "files\gen.exe 100000 100000 --tree=dandelion_top --order=shuffle --color=mixed --query=sqrt --seed=95" "tests\96" 96
call scripts\gen-input-via-stdout.bat "files\gen.exe 100000 300000 --tree=dandelion_top --order=shuffle --color=mixed --query=full --seed=96" "tests\97" 97
call scripts\gen-input-via-stdout.bat "files\gen.exe 100000 100000 --tree=dandelion_top --order=shuffle --color=same --query=mixed --seed=97" "tests\98" 98
call scripts\gen-input-via-stdout.bat "files\gen.exe 100000 300000 --tree=dandelion_top --order=shuffle --color=few --query=mixed --seed=98" "tests\99" 99
call scripts\gen-input-via-stdout.bat "files\gen.exe 100000 300000 --tree=dandelion_top --order=shuffle --color=medium --query=mixed --seed=99" "tests\100" 100
call scripts\gen-input-via-stdout.bat "files\gen.exe 100000 300000 --tree=dandelion_top --order=shuffle --color=random --query=mixed --seed=100" "tests\101" 101
call scripts\gen-input-via-stdout.bat "files\gen.exe 100000 100000 --tree=dandelion_top --order=shuffle --color=many --query=mixed --seed=101" "tests\102" 102
call scripts\gen-input-via-stdout.bat "files\gen.exe 100000 300000 --tree=dandelion_top --order=shuffle --color=mixed --query=mixed --seed=102" "tests\103" 103
call scripts\gen-input-via-stdout.bat "files\gen.exe 100000 300000 --tree=dandelion_bottom --order=shuffle --color=mixed --query=random --seed=103" "tests\104" 104
call scripts\gen-input-via-stdout.bat "files\gen.exe 100000 100000 --tree=dandelion_bottom --order=shuffle --color=mixed --query=point --seed=104" "tests\105" 105
call scripts\gen-input-via-stdout.bat "files\gen.exe 100000 100000 --tree=dandelion_bottom --order=shuffle --color=mixed --query=sqrt --seed=105" "tests\106" 106
call scripts\gen-input-via-stdout.bat "files\gen.exe 100000 300000 --tree=dandelion_bottom --order=shuffle --color=mixed --query=full --seed=106" "tests\107" 107
call scripts\gen-input-via-stdout.bat "files\gen.exe 100000 100000 --tree=dandelion_bottom --order=shuffle --color=same --query=mixed --seed=107" "tests\108" 108
call scripts\gen-input-via-stdout.bat "files\gen.exe 100000 300000 --tree=dandelion_bottom --order=shuffle --color=few --query=mixed --seed=108" "tests\109" 109
call scripts\gen-input-via-stdout.bat "files\gen.exe 100000 300000 --tree=dandelion_bottom --order=shuffle --color=medium --query=mixed --seed=109" "tests\110" 110
call scripts\gen-input-via-stdout.bat "files\gen.exe 100000 300000 --tree=dandelion_bottom --order=shuffle --color=random --query=mixed --seed=110" "tests\111" 111
call scripts\gen-input-via-stdout.bat "files\gen.exe 100000 100000 --tree=dandelion_bottom --order=shuffle --color=many --query=mixed --seed=111" "tests\112" 112
call scripts\gen-input-via-stdout.bat "files\gen.exe 100000 300000 --tree=dandelion_bottom --order=shuffle --color=mixed --query=mixed --seed=112" "tests\113" 113
call scripts\gen-answer.bat tests\01 tests\01.a "tests" ""
call scripts\gen-answer.bat tests\02 tests\02.a "tests" ""
call scripts\gen-answer.bat tests\03 tests\03.a "tests" ""
call scripts\gen-answer.bat tests\04 tests\04.a "tests" ""
call scripts\gen-answer.bat tests\05 tests\05.a "tests" ""
call scripts\gen-answer.bat tests\06 tests\06.a "tests" ""
call scripts\gen-answer.bat tests\07 tests\07.a "tests" ""
call scripts\gen-answer.bat tests\08 tests\08.a "tests" ""
call scripts\gen-answer.bat tests\09 tests\09.a "tests" ""
call scripts\gen-answer.bat tests\10 tests\10.a "tests" ""
call scripts\gen-answer.bat tests\11 tests\11.a "tests" ""
call scripts\gen-answer.bat tests\12 tests\12.a "tests" ""
call scripts\gen-answer.bat tests\13 tests\13.a "tests" ""
call scripts\gen-answer.bat tests\14 tests\14.a "tests" ""
call scripts\gen-answer.bat tests\15 tests\15.a "tests" ""
call scripts\gen-answer.bat tests\16 tests\16.a "tests" ""
call scripts\gen-answer.bat tests\17 tests\17.a "tests" ""
call scripts\gen-answer.bat tests\18 tests\18.a "tests" ""
call scripts\gen-answer.bat tests\19 tests\19.a "tests" ""
call scripts\gen-answer.bat tests\20 tests\20.a "tests" ""
call scripts\gen-answer.bat tests\21 tests\21.a "tests" ""
call scripts\gen-answer.bat tests\22 tests\22.a "tests" ""
call scripts\gen-answer.bat tests\23 tests\23.a "tests" ""
call scripts\gen-answer.bat tests\24 tests\24.a "tests" ""
call scripts\gen-answer.bat tests\25 tests\25.a "tests" ""
call scripts\gen-answer.bat tests\26 tests\26.a "tests" ""
call scripts\gen-answer.bat tests\27 tests\27.a "tests" ""
call scripts\gen-answer.bat tests\28 tests\28.a "tests" ""
call scripts\gen-answer.bat tests\29 tests\29.a "tests" ""
call scripts\gen-answer.bat tests\30 tests\30.a "tests" ""
call scripts\gen-answer.bat tests\31 tests\31.a "tests" ""
call scripts\gen-answer.bat tests\32 tests\32.a "tests" ""
call scripts\gen-answer.bat tests\33 tests\33.a "tests" ""
call scripts\gen-answer.bat tests\34 tests\34.a "tests" ""
call scripts\gen-answer.bat tests\35 tests\35.a "tests" ""
call scripts\gen-answer.bat tests\36 tests\36.a "tests" ""
call scripts\gen-answer.bat tests\37 tests\37.a "tests" ""
call scripts\gen-answer.bat tests\38 tests\38.a "tests" ""
call scripts\gen-answer.bat tests\39 tests\39.a "tests" ""
call scripts\gen-answer.bat tests\40 tests\40.a "tests" ""
call scripts\gen-answer.bat tests\41 tests\41.a "tests" ""
call scripts\gen-answer.bat tests\42 tests\42.a "tests" ""
call scripts\gen-answer.bat tests\43 tests\43.a "tests" ""
call scripts\gen-answer.bat tests\44 tests\44.a "tests" ""
call scripts\gen-answer.bat tests\45 tests\45.a "tests" ""
call scripts\gen-answer.bat tests\46 tests\46.a "tests" ""
call scripts\gen-answer.bat tests\47 tests\47.a "tests" ""
call scripts\gen-answer.bat tests\48 tests\48.a "tests" ""
call scripts\gen-answer.bat tests\49 tests\49.a "tests" ""
call scripts\gen-answer.bat tests\50 tests\50.a "tests" ""
call scripts\gen-answer.bat tests\51 tests\51.a "tests" ""
call scripts\gen-answer.bat tests\52 tests\52.a "tests" ""
call scripts\gen-answer.bat tests\53 tests\53.a "tests" ""
call scripts\gen-answer.bat tests\54 tests\54.a "tests" ""
call scripts\gen-answer.bat tests\55 tests\55.a "tests" ""
call scripts\gen-answer.bat tests\56 tests\56.a "tests" ""
call scripts\gen-answer.bat tests\57 tests\57.a "tests" ""
call scripts\gen-answer.bat tests\58 tests\58.a "tests" ""
call scripts\gen-answer.bat tests\59 tests\59.a "tests" ""
call scripts\gen-answer.bat tests\60 tests\60.a "tests" ""
call scripts\gen-answer.bat tests\61 tests\61.a "tests" ""
call scripts\gen-answer.bat tests\62 tests\62.a "tests" ""
call scripts\gen-answer.bat tests\63 tests\63.a "tests" ""
call scripts\gen-answer.bat tests\64 tests\64.a "tests" ""
call scripts\gen-answer.bat tests\65 tests\65.a "tests" ""
call scripts\gen-answer.bat tests\66 tests\66.a "tests" ""
call scripts\gen-answer.bat tests\67 tests\67.a "tests" ""
call scripts\gen-answer.bat tests\68 tests\68.a "tests" ""
call scripts\gen-answer.bat tests\69 tests\69.a "tests" ""
call scripts\gen-answer.bat tests\70 tests\70.a "tests" ""
call scripts\gen-answer.bat tests\71 tests\71.a "tests" ""
call scripts\gen-answer.bat tests\72 tests\72.a "tests" ""
call scripts\gen-answer.bat tests\73 tests\73.a "tests" ""
call scripts\gen-answer.bat tests\74 tests\74.a "tests" ""
call scripts\gen-answer.bat tests\75 tests\75.a "tests" ""
call scripts\gen-answer.bat tests\76 tests\76.a "tests" ""
call scripts\gen-answer.bat tests\77 tests\77.a "tests" ""
call scripts\gen-answer.bat tests\78 tests\78.a "tests" ""
call scripts\gen-answer.bat tests\79 tests\79.a "tests" ""
call scripts\gen-answer.bat tests\80 tests\80.a "tests" ""
call scripts\gen-answer.bat tests\81 tests\81.a "tests" ""
call scripts\gen-answer.bat tests\82 tests\82.a "tests" ""
call scripts\gen-answer.bat tests\83 tests\83.a "tests" ""
call scripts\gen-answer.bat tests\84 tests\84.a "tests" ""
call scripts\gen-answer.bat tests\85 tests\85.a "tests" ""
call scripts\gen-answer.bat tests\86 tests\86.a "tests" ""
call scripts\gen-answer.bat tests\87 tests\87.a "tests" ""
call scripts\gen-answer.bat tests\88 tests\88.a "tests" ""
call scripts\gen-answer.bat tests\89 tests\89.a "tests" ""
call scripts\gen-answer.bat tests\90 tests\90.a "tests" ""
call scripts\gen-answer.bat tests\91 tests\91.a "tests" ""
call scripts\gen-answer.bat tests\92 tests\92.a "tests" ""
call scripts\gen-answer.bat tests\93 tests\93.a "tests" ""
call scripts\gen-answer.bat tests\94 tests\94.a "tests" ""
call scripts\gen-answer.bat tests\95 tests\95.a "tests" ""
call scripts\gen-answer.bat tests\96 tests\96.a "tests" ""
call scripts\gen-answer.bat tests\97 tests\97.a "tests" ""
call scripts\gen-answer.bat tests\98 tests\98.a "tests" ""
call scripts\gen-answer.bat tests\99 tests\99.a "tests" ""
call scripts\gen-answer.bat tests\100 tests\100.a "tests" ""
call scripts\gen-answer.bat tests\101 tests\101.a "tests" ""
call scripts\gen-answer.bat tests\102 tests\102.a "tests" ""
call scripts\gen-answer.bat tests\103 tests\103.a "tests" ""
call scripts\gen-answer.bat tests\104 tests\104.a "tests" ""
call scripts\gen-answer.bat tests\105 tests\105.a "tests" ""
call scripts\gen-answer.bat tests\106 tests\106.a "tests" ""
call scripts\gen-answer.bat tests\107 tests\107.a "tests" ""
call scripts\gen-answer.bat tests\108 tests\108.a "tests" ""
call scripts\gen-answer.bat tests\109 tests\109.a "tests" ""
call scripts\gen-answer.bat tests\110 tests\110.a "tests" ""
call scripts\gen-answer.bat tests\111 tests\111.a "tests" ""
call scripts\gen-answer.bat tests\112 tests\112.a "tests" ""
call scripts\gen-answer.bat tests\113 tests\113.a "tests" ""

