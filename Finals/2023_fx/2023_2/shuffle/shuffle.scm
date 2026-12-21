;; არ მოგეთხოვებათ ამ ფუნქციის იმპლემენტაცია თუ 70% გაკმაყოფილებთ
;;(define (half seq)
  ;;(if (null? seq) '()
   ;; (cons (car seq) (half (reverse (cdr (reverse (cdr seq))))))
  ;;)  
;;)

(define (half-helper seq n) 
  (if (= (length seq) n) '()
    (cons (car seq) (half-helper (cdr seq) n))
  )
)

(define (half seq)
  (half-helper seq (div (length seq) 2))
)
; 1234 -> 1423
; 1 2 3 4
; 4 3 2 1
; (1 4) (2 3) (3 2) (4 1)
; (1 4 2 3 3 2 4 1) 


(define (shuffle cards)
  (half (apply append
    (map
      (lambda (x y) (list x y))
      cards (reverse cards)
    )
  ))
)

;; half ფუნქციის ტესტები - არ მოგეთხოვებათ ამ ტესტების გატარება თუ 70% გაკმაყოფილებთ
(display "Testing half function")(newline)
(display (if (equal? (half '(1 2 3 4)) '(1 2)) "HALF: 1 SUCCESS" "HALF: 1 FAILURE"))(newline)
(display (if (equal? (half '(1 3 5 2 6 4)) '(1 3 5)) "HALF: 2 SUCCESS" "HALF: 2 FAILURE"))(newline)
(display (if (equal? (half '(1 2)) '(1)) "HALF: 3 SUCCESS" "HALF: 3 FAILURE"))(newline)
(display (if (equal? (half '(7 2 18 20 3 14 5 11 10 8 17 12 1 19 15 9 16 4 13 6)) '(7 2 18 20 3 14 5 11 10 8)) "HALF: 4 SUCCESS" "HALF: 4 FAILURE"))(newline)
(display (if (equal? (half '(37 12 16 8 14 41 43 40 3 27 9 30 48 44 17 49 39 1 6 50 46 28 5 21 2 7 25 47 18 23 26 19 11 34 4 36 31 42 32 29 20 13 35 10 15 22 38 45 24 33)) '(37 12 16 8 14 41 43 40 3 27 9 30 48 44 17 49 39 1 6 50 46 28 5 21 2)) "HALF: 5 SUCCESS" "HALF: 5 FAILURE"))(newline)

(newline)

;; shuffle ფუნქციის ტესტები
(display "Testing shuffle function")(newline)
(display (if (equal? (shuffle '(1 2 3 4)) '(1 4 2 3)) "SHUFFLE: 1 SUCCESS" "SHUFFLE: 1 FAILURE"))(newline)
(display (if (equal? (shuffle '(1 3 5 2 6 4)) '(1 4 3 6 5 2)) "SHUFFLE: 2 SUCCESS" "SHUFFLE: 2 FAILURE"))(newline)
(display (if (equal? (shuffle '(1 2)) '(1 2)) "SHUFFLE: 3 SUCCESS" "SHUFFLE: 3 FAILURE"))(newline)
(display (if (equal? (shuffle '(7 2 18 20 3 14 5 11 10 8 17 12 1 19 15 9 16 4 13 6)) '(7 6 2 13 18 4 20 16 3 9 14 15 5 19 11 1 10 12 8 17)) "SHUFFLE: 4 SUCCESS" "SHUFFLE: 4 FAILURE"))(newline)
(display (if (equal? (shuffle '(37 12 16 8 14 41 43 40 3 27 9 30 48 44 17 49 39 1 6 50 46 28 5 21 2 7 25 47 18 23 26 19 11 34 4 36 31 42 32 29 20 13 35 10 15 22 38 45 24 33)) '(37 33 12 24 16 45 8 38 14 22 41 15 43 10 40 35 3 13 27 20 9 29 30 32 48 42 44 31 17 36 49 4 39 34 1 11 6 19 50 26 46 23 28 18 5 47 21 25 2 7)) "SHUFFLE: 5 SUCCESS" "SHUFFLE: 5 FAILURE"))(newline)


