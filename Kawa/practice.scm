;; ---------- Part 1: simple functions, if / cond ----------

;; 1. (square x) -> x squared
;;    (square 5) => 25
(define (square x)
  (* x x))

;; 2. (my-abs x) -> absolute value, using if
;;    (my-abs -7) => 7
(define (my-abs x)
  (if (< x 0)
      (- x)
      x))

;; 3. (sign x) -> -1 if negative, 0 if zero, 1 if positive. Use cond
;;    (sign -3) => -1
(define (sign x)
  (cond ((< x 0) -1)
        ((> x 0) 1)
        (else 0)))


;; ---------- Part 2: recursion on numbers ----------

;; 4. (factorial n) -> n!
;;    (factorial 5) => 120
(define (factorial n)
  (if (= n 0)
      1
      (* n (factorial (- n 1)))))

;; 5. (digit-sum n) -> sum of the digits. Use quotient and remainder
;;    (digit-sum 153) => 9
(define (digit-sum n)
  (if (= n 0)
      0
      (+ (remainder n 10)
         (digit-sum (quotient n 10)))))

;; 6. (digit-count n) -> number of digits (assume (digit-count 0) => 1)
;;    (digit-count 153) => 3
(define (digit-count n)
  (if (< n 10)
      1
      (+ 1 (digit-count (quotient n 10)))))


;; ---------- Part 3: recursion on lists (car / cdr / cons / null?) ----------

;; 7. (my-length lst) -> length of the list, without using length
;;    (my-length '(a b c)) => 3
(define (my-length lst)
  (if (null? lst)
  0
  (+ 1 (my-length (cdr lst)))))

;; 8. (sum-list lst) -> sum of the list's elements, using recursion
;;    (sum-list '(1 2 3 4)) => 10
(define (sum-list lst)
  (if (null? lst)
  0
  (+ (car lst) (sum-list (cdr lst)))))

;; 9. (count-occ x lst) -> how many times x appears in the list
;;    (count-occ 2 '(1 2 3 2 2)) => 3
(define (count-occ x lst)
  (if (null? lst)
  0
  (let ((y (car lst)))
  (cond ((= x y) (+ 1 (count-occ x (cdr lst))))
        (else (count-occ x (cdr lst)))))))

;; 10. (my-append a b) -> join two lists, without using append
;;     (my-append '(1 2) '(3 4)) => (1 2 3 4)
(define (my-append a b)
  (if (null? a)
  b
    (cons (car a) (my-append (cdr a) b))))


;; ---------- Part 4: map / apply / lambda (no recursion!) ----------

;; 11. (double-all lst) -> every element doubled. Only map + lambda
;;     (double-all '(1 2 3)) => (2 4 6)
(define (double-all lst)
  'implement-me!)

;; 12. (sum-squares lst) -> sum of squares. Only apply + map
;;     (sum-squares '(1 2 3)) => 14
(define (sum-squares lst)
  'implement-me!)


;; ==========================================================
;;  !!! DO NOT CHANGE ANYTHING BELOW THIS LINE !!!
;; ==========================================================

(define (check name expected actual)
  (display (if (equal? expected actual)
               (string-append name ": SUCCESS")
               (string-append name ": FAILURE")))
  (newline))

(check "1  square"      25        (square 5))
(check "1  square"      0         (square 0))
(check "2  my-abs"      7         (my-abs -7))
(check "2  my-abs"      4         (my-abs 4))
(check "3  sign"        -1        (sign -3))
(check "3  sign"        0         (sign 0))
(check "3  sign"        1         (sign 42))
(check "4  factorial"   1         (factorial 0))
(check "4  factorial"   120       (factorial 5))
(check "5  digit-sum"   9         (digit-sum 153))
(check "5  digit-sum"   0         (digit-sum 0))
(check "6  digit-count" 3         (digit-count 153))
(check "6  digit-count" 1         (digit-count 7))
(check "7  my-length"   0         (my-length '()))
(check "7  my-length"   3         (my-length '(a b c)))
(check "8  sum-list"    10        (sum-list '(1 2 3 4)))
(check "8  sum-list"    0         (sum-list '()))
(check "9  count-occ"   3         (count-occ 2 '(1 2 3 2 2)))
(check "9  count-occ"   0         (count-occ 9 '(1 2 3)))
(check "10 my-append"   '(1 2 3 4) (my-append '(1 2) '(3 4)))
(check "10 my-append"   '(5)      (my-append '() '(5)))
(check "11 double-all"  '(2 4 6)  (double-all '(1 2 3)))
(check "11 double-all"  '()       (double-all '()))
(check "12 sum-squares" 14        (sum-squares '(1 2 3)))
(check "12 sum-squares" 0         (sum-squares '()))