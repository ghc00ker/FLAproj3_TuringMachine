; Multiplication: a^i * b^j -> c^(i*j)
; Simple strategy using 2 tapes

#Q = {start,validate,scan_a,mark_a,scan_b,add_c,restore_b,next_a,cleanup,write_result,halt}

#S = {a,b}

#G = {a,b,c,_,X,Y}

#q0 = start

#B = _

#F = {halt}

#N = 2

; Validate input starts with 'a'
start a_ a_ r* validate
start __ __ ** halt

; Scan to end
validate a_ a_ r* validate
validate b_ b_ r* validate
validate __ __ l* scan_a

; Scan back to find first 'a'
scan_a b_ b_ l* scan_a
scan_a Y_ Y_ l* scan_a
scan_a a_ X_ r* scan_b
scan_a X_ X_ l* scan_a
scan_a __ __ r* cleanup

; Scan to first 'b'
scan_b a_ a_ r* scan_b
scan_b X_ X_ r* scan_b
scan_b b_ Y_ *r add_c
scan_b Y_ Y_ r* scan_b
scan_b __ __ l* restore_b

; Add 'c' to tape2
add_c *_ *c rr* add_c
add_c *c *c rr* add_c
add_c _* _* l** restore_b

; Restore Y to b
restore_b Y* b* l** restore_b
restore_b b* b* l** restore_b
restore_b X* X* l** scan_a

; Cleanup and prepare output
cleanup X_ __ r** cleanup
cleanup a_ __ r** cleanup
cleanup b_ __ r** cleanup
cleanup Y_ __ r** cleanup
cleanup __ __ l** write_result

; Copy tape2 to tape1
write_result _c c_ l** write_result
write_result __ __ r** halt
