;; ---------- Part A: building lists with recursion + cons ----------

;; 1. (square-all lst) -> every element squared
;;    (square-all '(1 2 3)) => (1 4 9)
(define (square-all lst)
  (if (null? lst)
  '()
  (let ((x (car lst)))
    (cons (* x x) (square-all (cdr lst))))))

;; 2. (only-odds lst) -> keep only odd numbers
;;    (only-odds '(1 2 3 4 5)) => (1 3 5)
(define (only-odds lst)
  (if (null? lst)
  '()
  (let ((x (car lst)))
    (cond ((even? x) (only-odds (cdr lst)))
          (else (cons x (only-odds (cdr lst))))))))

;; 3. (remove-all x lst) -> remove every occurrence of x
;;    (remove-all 2 '(1 2 3 2)) => (1 3)
(define (remove-all x lst)
  (if (null? lst)
  '()
  (let ((y (car lst)))
    (cond ((= x y) (remove-all x (cdr lst)))
          (else (cons y (remove-all x (cdr lst))))))))

;; 4. (range a b) -> list of numbers from a to b (inclusive)
;;    (range 1 5) => (1 2 3 4 5)
(define (range a b)
  (range-helper b a '()))

(define (range-helper a b lst)
  (cond ((< a b) lst)
        (else (range-helper (- a 1) b (cons a lst)))))

;; 5. (take n lst) -> first n elements
;;    (take 2 '(a b c d)) => (a b)
(define (take n lst)
  (if (= n 0)
  '()
    (cons (car lst)
      (take (- n 1) (cdr lst)))))

;; 6. (drop n lst) -> list without its first n elements
;;    (drop 2 '(a b c d)) => (c d)
(define (drop n lst)
  (if (= n 0)
  lst
  (drop (- n 1) (cdr lst))))

;; 7. (my-reverse lst) -> reversed list, without using reverse
;;    (my-reverse '(1 2 3)) => (3 2 1)
(define (my-reverse lst)
  (if (null? lst)
  '()
  (append (my-reverse (cdr lst)) (cons (car lst) '()))))

;; 8. (zip a b) -> pairs of elements as 2-element lists (same length lists)
;;    (zip '(1 2 3) '(a b c)) => ((1 a) (2 b) (3 c))
(define (zip a b)
  (if (null? a)
  '()
    (cons (cons (car a) (list (car b)))
      (zip (cdr a) (cdr b)))))


;; ---------- Part B: lambda / map / filter / apply (no recursion!) ----------

;; 9. (add-n n lst) -> add n to every element. map + lambda
;;    (add-n 10 '(1 2 3)) => (11 12 13)
(define (add-n n lst)
  'implement-me!)

;; 10. (sum-pairs a b) -> element-by-element sum of two lists. map with 2 lists
;;     (sum-pairs '(1 2 3) '(10 20 30)) => (11 22 33)
(define (sum-pairs a b)
  'implement-me!)

;; 11. (list-max lst) -> largest element (non-empty list). apply
;;     (list-max '(4 9 2)) => 9
(define (list-max lst)
  'implement-me!)

;; 12. (count-if-positive lst) -> how many elements are > 0. filter + length
;;     (count-if-positive '(-1 2 0 5)) => 2
(define (count-if-positive lst)
  'implement-me!)

;; 13. (dot-product a b) -> sum of products: (1*4 + 2*5 + 3*6). apply + map
;;     (dot-product '(1 2 3) '(4 5 6)) => 32
(define (dot-product a b)
  'implement-me!)

;; 14. (zip2 a b) -> same as zip from Part A, but with map + list (one line!)
;;     (zip2 '(1 2) '(a b)) => ((1 a) (2 b))
(define (zip2 a b)
  'implement-me!)

;; 15. (num-occurrences seq) -> for every element, how many times it appears
;;     in the whole list. map + lambda + filter (this is from the 2022 final!)
;;     (num-occurrences '(1 2 1 3 1)) => (3 1 3 1 3)
(define (num-occurrences seq)
  'implement-me!)


;; ==========================================================
;;  !!! DO NOT CHANGE ANYTHING BELOW THIS LINE !!!
;; ==========================================================

(define (check name expected actual)
  (display (if (equal? expected actual)
               (string-append name ": SUCCESS")
               (string-append name ": FAILURE")))
  (newline))

(check "1  square-all"        '(1 4 9)          (square-all '(1 2 3)))
(check "1  square-all"        '()               (square-all '()))
(check "2  only-odds"         '(1 3 5)          (only-odds '(1 2 3 4 5)))
(check "2  only-odds"         '()               (only-odds '(2 4)))
(check "3  remove-all"        '(1 3)            (remove-all 2 '(1 2 3 2)))
(check "3  remove-all"        '(1 2)            (remove-all 9 '(1 2)))
(check "4  range"             '(1 2 3 4 5)      (range 1 5))
(check "4  range"             '(7)              (range 7 7))
(check "5  take"              '(a b)            (take 2 '(a b c d)))
(check "5  take"              '()               (take 0 '(a b)))
(check "6  drop"              '(c d)            (drop 2 '(a b c d)))
(check "6  drop"              '(a b)            (drop 0 '(a b)))
(check "7  my-reverse"        '(3 2 1)          (my-reverse '(1 2 3)))
(check "7  my-reverse"        '()               (my-reverse '()))
(check "8  zip"               '((1 a) (2 b) (3 c)) (zip '(1 2 3) '(a b c)))
(check "8  zip"               '()               (zip '() '()))
(check "9  add-n"             '(11 12 13)       (add-n 10 '(1 2 3)))
(check "10 sum-pairs"         '(11 22 33)       (sum-pairs '(1 2 3) '(10 20 30)))
(check "11 list-max"          9                 (list-max '(4 9 2)))
(check "11 list-max"          -1                (list-max '(-5 -1 -3)))
(check "12 count-if-positive" 2                 (count-if-positive '(-1 2 0 5)))
(check "12 count-if-positive" 0                 (count-if-positive '()))
(check "13 dot-product"       32                (dot-product '(1 2 3) '(4 5 6)))
(check "14 zip2"              '((1 a) (2 b))    (zip2 '(1 2) '(a b)))
(check "15 num-occurrences"   '(3 1 3 1 3)      (num-occurrences '(1 2 1 3 1)))
(check "15 num-occurrences"   '()               (num-occurrences '()))
