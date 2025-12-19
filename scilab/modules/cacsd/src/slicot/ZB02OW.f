      LOGICAL FUNCTION ZB02OW( ZALPHA, BETA )
C
C     PURPOSE
C
C     To select the stable generalized eigenvalues for solving the
C     continuous-time algebraic Riccati equation (complex version of SB02OW).
C
C     ARGUMENTS
C
C     Input/Output Parameters
C
C     ZALPHA  (input) COMPLEX*16
C             The numerator of the current eigenvalue
C             considered.
C
C     BETA    (input) DOUBLE PRECISION
C             The (real) denominator of the current eigenvalue
C             considered. It is assumed that BETA <> 0 (regular case).
C
C     METHOD
C
C     The function value ZB02OW is set to .TRUE. for a stable eigenvalue
C     and to .FALSE., otherwise.
C
C     REFERENCES
C
C     None.
C
C     NUMERICAL ASPECTS
C
C     None.
C
C     CONTRIBUTOR
C
C     Release 3.0: V. Sima, Katholieke Univ. Leuven, Belgium, Sep. 1997.
C     Supersedes Release 2.0 routine SB02CW by P. Van Dooren, Philips
C     Research Laboratory, Brussels, Belgium.
C
C     REVISIONS
C
C     -
C
C     KEYWORDS
C
C     Algebraic Riccati equation, closed loop system, continuous-time
C     system, optimal regulator, Schur form.
C
C     ******************************************************************
C
      DOUBLE PRECISION   ZERO
      PARAMETER          ( ZERO = 0.0D0 )
C     .. Scalar Arguments ..
      COMPLEX*16         ALPHA, BETA
C     .. Intrinsic Functions ..
      INTRINSIC         DREAL
C     .. Executable Statements ..
C
      if (ABS(BETA).ne.ZERO) then
         ZB02OW =  DREAL( ALPHA / BETA ).LT.ZERO 
      else
         ZB02OW = .FALSE.
      endif
C
      RETURN
C *** Last line of ZB02OW ***
      END
