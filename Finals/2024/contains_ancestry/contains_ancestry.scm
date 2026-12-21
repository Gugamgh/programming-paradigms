(define (contains-ancestry root seq)
  ;(display root) (display seq) (newline)
  (if (and (= (length seq) 1) (= (car seq) (car root))) #t
  (if (null? seq) #t
    (eval (cons 'or (map 
      (lambda (x) (if (= (car root) (car seq)) (contains-ancestry x (cdr seq)) (contains-ancestry x  seq)))
      (cdr root)
    )))
  ))
)



;; contains-ancestry ფუნქციის ტესტები
(display "Testing contains-ancestry")(newline)
(display (if (equal? #f (contains-ancestry '(1) '(2))) "contains-ancestry: 1 SUCCESS" "contains-ancestry: 1 FAILURE"))(newline)
(display (if (equal? #t (contains-ancestry '(1) '(1))) "contains-ancestry: 2 SUCCESS" "contains-ancestry: 2 FAILURE"))(newline)
(display (if (equal? #t (contains-ancestry '(1 (2 (3) (4)) (5 (6) (7 (8)))) '(1 2 4))) "contains-ancestry: 3 SUCCESS" "contains-ancestry: 3 FAILURE"))(newline)
(display (if (equal? #t (contains-ancestry '(1 (2 (3) (4)) (5 (6) (7 (8)))) '(1 8))) "contains-ancestry: 4 SUCCESS" "contains-ancestry: 4 FAILURE"))(newline)
(display (if (equal? #t (contains-ancestry '(1 (2 (3) (4)) (5 (6) (7 (8)))) '(1 7 8))) "contains-ancestry: 5 SUCCESS" "contains-ancestry: 5 FAILURE"))(newline)
(display (if (equal? #t (contains-ancestry '(1 (2 (3) (4)) (5 (6) (7 (8)))) '(1 5 8))) "contains-ancestry: 6 SUCCESS" "contains-ancestry: 6 FAILURE"))(newline)
(display (if (equal? #t (contains-ancestry '(1 (2 (3) (4)) (5 (6) (7 (8)))) '(1 5 7 8))) "contains-ancestry: 7 SUCCESS" "contains-ancestry: 7 FAILURE"))(newline)
(display (if (equal? #t (contains-ancestry '(1 (2 (3) (4)) (5 (6) (7 (8)))) '(5 8))) "contains-ancestry: 8 SUCCESS" "contains-ancestry: 8 FAILURE"))(newline)
