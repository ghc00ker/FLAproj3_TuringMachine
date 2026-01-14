; Check if input is 1^(2^k) for k >= 0

#Q = {start,check_single,loop,find1,back,check_end,restore,count,c_one,c_more,go_left_t,go_left_f,wt0,wt1,wt2,wt3,wt4,wf0,wf1,wf2,wf3,wf4,wf5,halt}

#S = {1}

#G = {1,_,X,t,r,u,e,f,a,l,s}

#q0 = start

#B = _

#F = {halt}

#N = 1

; Check empty input
start _ _ * go_left_f
start 1 1 r check_single

; If single 1, return true
check_single _ _ l go_left_t
check_single 1 1 r loop

; Mark pairs: find first 1
loop _ _ l check_end
loop X X r loop
loop 1 X r find1

; Find second 1
find1 _ _ l check_end
find1 X X r find1
find1 1 X l back

; Go back
back X X l back
back _ _ r loop

; Check if any 1 remains (odd)
check_end X X l check_end
check_end 1 1 * go_left_f
check_end _ _ r restore

; Restore X to 1
restore X 1 r restore
restore _ _ l count

; Count restored 1's
count 1 1 l count
count _ _ r c_one

; Check if exactly one 1
c_one 1 1 r c_more
c_more 1 1 r loop
c_more _ _ l go_left_t

; Go left for true
go_left_t 1 1 l go_left_t
go_left_t _ _ r wt0

; Write "true"
wt0 1 t r wt1
wt0 _ t r wt1

wt1 1 r r wt2
wt1 _ r r wt2

wt2 1 u r wt3
wt2 _ u r wt3

wt3 1 e r wt4
wt3 _ e r wt4

wt4 1 _ r wt4
wt4 _ _ l halt

; Go left for false
go_left_f 1 1 l go_left_f
go_left_f X X l go_left_f
go_left_f _ _ r wf0

; Write "false"
wf0 1 f r wf1
wf0 X f r wf1
wf0 _ f r wf1

wf1 1 a r wf2
wf1 X a r wf2
wf1 _ a r wf2

wf2 1 l r wf3
wf2 X l r wf3
wf2 _ l r wf3

wf3 1 s r wf4
wf3 X s r wf4
wf3 _ s r wf4

wf4 1 e r wf5
wf4 X e r wf5
wf4 _ e r wf5

wf5 1 _ r wf5
wf5 X _ r wf5
wf5 _ _ l halt
