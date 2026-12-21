;; ================================
;; TODO: Implement this function
;; ================================

(define (contains-ancestry root seq)
  (cond
    ((null? seq) #t)
    ((null? root) #f)
    ((null? (cdr root)) #t)
    ((= (car root) (car seq)) (contains-ancestry (cadr root) (cdr seq) ))
    (else (contains-ancestry (cadr root) seq ) )
  )
)

;; ================================
;; Tests (DO NOT CHANGE)
;; ================================

(display "Testing contains-ancestry")(newline)

(display
 (if (equal? #f (contains-ancestry '(1) '(2)))
     "contains-ancestry: 1 SUCCESS"
     "contains-ancestry: 1 FAILURE"))
(newline)

(display
 (if (equal? #t (contains-ancestry '(1) '(1)))
     "contains-ancestry: 2 SUCCESS"
     "contains-ancestry: 2 FAILURE"))
(newline)

(display
 (if (equal? #t
             (contains-ancestry
              '(1 (2 (3) (4)) (5 (6 (7)) (8)))
              '(1 2 3)))
     "contains-ancestry: 3 SUCCESS"
     "contains-ancestry: 3 FAILURE"))
(newline)

(display
 (if (equal? #t
             (contains-ancestry
              '(1 (2 (3) (4)) (5 (6 (7)) (8)))
              '(2 4)))
     "contains-ancestry: 4 SUCCESS"
     "contains-ancestry: 4 FAILURE"))
(newline)

(display
 (if (equal? #t
             (contains-ancestry
              '(1 (2 (3) (4)) (5 (6 (7)) (8)))
              '(5 6 7)))
     "contains-ancestry: 5 SUCCESS"
     "contains-ancestry: 5 FAILURE"))
(newline)

(display
 (if (equal? #t
             (contains-ancestry
              '(1 (2 (3) (4)) (5 (6 (7)) (8)))
              '(6 7)))
     "contains-ancestry: 6 SUCCESS"
     "contains-ancestry: 6 FAILURE"))
(newline)

(display
 (if (equal? #t
             (contains-ancestry
              '(1 (2 (3) (4)) (5 (6 (7)) (8)))
              '(8)))
     "contains-ancestry: 7 SUCCESS"
     "contains-ancestry: 7 FAILURE"))
(newline)

(display
 (if (equal? #t
             (contains-ancestry
              '(1 (2 (3) (4)) (5 (6 (7)) (8)))
              '()))
     "contains-ancestry: 8 SUCCESS"
     "contains-ancestry: 8 FAILURE"))
(newline)
