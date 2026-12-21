



(define (distance point1 point2)
   (sqrt (apply + (map (lambda (x y)  (* (- x y) (- x y))) point1 point2)))
)



(define (perimeter vertices)
  (apply + (map (lambda (x y) (distance x y)) vertices (append (cdr vertices) (list (car vertices))) ))
)



;; distance და perimeter ფუნქციის ტესტები ;; 

(define (eps? a b)
  (<= (abs (- a b)) 1e-9))

(display "RUNNING DISTANCE TESTS")(newline)

(display (if (eps? (distance '(0 0) '(0 1)) 1.0) "distance: 0 SUCCESS" "distance: 0 FAILURE"))(newline)
(display (if (eps? (distance '(-68.4486928052513 24.2112488145595) '(-76 -18)) 42.8813685279996) "distance: 1 SUCCESS" "distance: 1 FAILURE"))(newline)
(display (if (eps? (distance '(-7564747.241281298 -8757365.70270277) '(15231639.745849865 7598786.395687361)) 28057066.33154498) "distance: 2 SUCCESS" "distance: 2 FAILURE"))(newline)
(display (if (eps? (distance '(7 3 -12) '(-8 -2 20)) 35.6931365951495) "distance: 3 SUCCESS" "distance: 3 FAILURE"))(newline)
(display (if (eps? (distance '(-3575.9990942940644 4931.473832999491 1003.234999003 5001.23 604) '(7649.473055006217 911.8044165949634 -40003.234999992 -12.0003 70002.891)) 81639.68458440472) "distance: 4 SUCCESS" "distance: 4 FAILURE"))(newline)

(newline)
(display "RUNNING PERIMETER TESTS")(newline)

(display (if (eps? (perimeter '((0 0) (0 1) (1 1) (1 0))) 4.0) "perimeter: 0 SUCCESS" "perimeter: 0 FAILURE"))(newline)
(display (if (eps? (perimeter '((-3 0) (0 3) (3 -1) (-3 -2))) 17.3254032174175021) "perimeter: 1 SUCCESS" "perimeter: 1 FAILURE"))(newline)
(display (if (eps? (perimeter '((1043 770) (551 990) (681 463))) 1556.3949033005850) "perimeter: 2 SUCCESS" "perimeter: 2 FAILURE"))(newline)
(display (if (eps? (perimeter '((458 695) (621 483) (877 469) (1035 636) (1061 825) (875 1023) (645 1033) (485 853))) 1847.48055064863230) "perimeter: 3 SUCCESS" "perimeter: 3 FAILURE"))(newline)
(display (if (eps? (perimeter '((-8 5) (-12 1) (-10 -6) (12 -4) (12 6) (0 12) (0 4) (-6 0))) 79.040361396208640) "perimeter: 4 SUCCESS" "perimeter: 4 FAILURE"))(newline)
(display (if (eps? (perimeter '((-4000 6000) (820.68 11531.78) (11585.4334 14574) (28694.631 -1703.147) (19255.97 -9529.7) (-2117.52578 -11427.82763) (-10854.137324833244 -9139.667464603428) (-12908.28111 -1001.09778) (2822.82 -7371.5437) (13301.5535 -5317.4) (17487.85 1859.1) (7945.176 4407.28) (-10880.14 1443.1) (-9944.1 11323.765) (-869.44 16758.14533))) 189882.58003242133) "perimeter: 5 SUCCESS" "perimeter: 5 FAILURE"))(newline)
(display (if (eps? (perimeter '((-32 6 7) (8.5 27.4 -1) (6.381 -18.854 2))) 138.8972380629419) "perimeter: 6 SUCCESS" "perimeter: 6 FAILURE"))(newline)
(display (if (eps? (perimeter '((-124 8 1 4) (8002 3002.234 40 1) (3001 401 30 1))) 17447.003636725683) "perimeter: 7 SUCCESS" "perimeter 7 FAILURE"))(newline)
(display (if (eps? (perimeter '((-18 -2 324 36 4) (-3 11 9 -33 121) (7 8 49 56 64) (5 2 25 10 4) (6.47 -7.07 41.8609 -45.7429 49.9849))) 909.8095573412074) "perimeter: 8 SUCCESS" "perimeter: 8 FAILURE"))(newline)
