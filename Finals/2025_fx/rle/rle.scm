(define (num elem lst sum)
  (if (null? lst)
      sum
      (if (equal? (car lst) elem)
          (num elem (cdr lst) (+ sum 1))
          sum)))


(define (encode-helper lst)
  (if (null? lst)
      '()
      (let ((n (num (car lst) lst 0)))
        (cons (list n (car lst))
              (encode-helper (list-tail lst n))))))


(define (encode lst)
  (if (null? lst)
      '()
      (encode-helper lst)))



















































; ტესტები
(define (test i function input expected)
  (display (format  #f "\nencode: ~s " i))
  (let ((result (function input)))
    (if (equal? (function input) expected)
      (display "SUCCESS")
      (begin
        (display "FAILURE\n")
        (format #t "expected ~s but result was ~s" expected result)
      )
    )
  )
)

(display "RUNNING ENCODE TESTS\n")

(test 1 encode '() '())
(test 2 encode '(x) '((1 x)))
(test 3 encode '(0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0) '((25 0)))
(test 4 encode '(a a a b b c a a) '((3 a) (2 b) (1 c) (2 a)))
(test 5 encode '(1 1 1 1 2 2 3) '((4 1) (2 2) (1 3)))
(test 6 encode '((1 2) (1 2) (1 2) a a (1 2) (1 2) 1 1 1 1 1 1)
      '((3 (1 2)) (2 a) (2 (1 2)) (6 1)))
(test 7 encode '(#t #t #t #f #f #t) '((3 #t) (2 #f) (1 #t)))
(test 8 encode (append
                  (make-list 12 'a)                    
                  '(b)                                 
                  (make-list 7 1)                      
                  '(2 3)                               
                  (make-list 5 #t)                     
                  '(#f)                                
                  (make-list 10 #\x)                   
                  '(#\y)                               
                  (make-list 3 "hi")                   
                  '("bye")                             
                  (make-list 4 '(1 2))                 
                  '((3 4))                             
                  '(z y z y z)                         
                  (make-list 15 'end))                
      '((12 a) (1 b) (7 1) (1 2) (1 3) (5 #t) (1 #f) (10 #\x) (1 #\y) (3 "hi") (1 "bye") (4 (1 2)) (1 (3 4)) (1 z) (1 y) (1 z) (1 y) (1 z) (15 end)))
(newline)
