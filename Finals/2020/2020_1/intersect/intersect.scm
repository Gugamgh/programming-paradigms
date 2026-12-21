(define (is_in lst x)
	(cond
		((null? lst) #f)
		((= (car lst) x) #t)
		(else (is_in (cdr lst) x))
	)
)

(define (remove_first lst x)
	(cond 
		((null? lst) '()) 
		((= (car lst) x) (cdr lst))
		(else (cons (car lst) (remove_first (cdr lst) x)))
	)
)

(define (intersect a b)
 (cond 
	((null? a) '())
	((> (length a) (length b)) (intersect b a))
	((equal? (is_in b (car a)) #t) (cons (car a) (intersect (cdr a) (remove_first b (car a)))))
	(else (intersect (cdr a) b))
 )
)

;; !!!ამ ხაზის ქვემოთ არაფერი შეცვალოთ!!!

;; 1
(display (if (equal? (intersect '(1 2 3 4 5 6)
				'(0 2 3 5 7))
		     '(2 3 5)) "1 SUCCESS" "1 FAILURE"))(newline)
;; 2
(display (if (equal? (intersect '(1 2 2 2)
				'(1 1 2 2))
		     '(1 2 2)) "2 SUCCESS" "2 FAILURE"))(newline)
;; 3
(display (if (equal? (intersect '()
				'(1 2 3))
		     '()) "3 SUCCESS" "3 FAILURE"))(newline)
;; 4
(display (if (equal? (intersect '(0 1 1 7 9 10 11 11 100)
				'(0 0 3 4 5 8 9 9 11 1000))
		     '(0 9 11)) "4 SUCCESS" "4 FAILURE"))(newline)

(display (if (equal? (intersect '(6 5 4 3 2 1)
				'(0 2 3 5 7))
		     '(2 3 5)) "5 SUCCESS" "5 FAILURE"))(newline)

(display (if (equal? (intersect '(4 2 8 10 2 1)
				'(5 4 9 0 1 2))
		     '(4 2 1)) "6 SUCCESS" "6 FAILURE"))(newline)			 