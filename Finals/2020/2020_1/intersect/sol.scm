;; =========================
;; List Intersection Problem
;; =========================

;; You may define helper functions if needed.


(define (contains lst elem)
    (cond
        ((null? lst) #f)
        ((= (car lst) elem) #t)
        (else (contains (cdr lst) elem))
    )
)

(define (unique lst)
    (cond
        ((null? lst) '())
        ((contains (cdr lst) (car lst)) (append '() (unique (cdr lst))) )
        (else (append (list(car lst)) (unique (cdr lst))))
    )
)

(define (intersect lst1 lst2)
  (apply append (map (lambda (x) (if (contains lst2 x) (list x) '())) (unique lst1)))
)


;; =========================
;; Tests (DO NOT MODIFY)
;; =========================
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