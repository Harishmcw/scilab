      LOGICAL FUNCTION ZB02OX( ZALPHA, ZBETA )
C
C     PURPOSE
C
C     To select the stable generalized eigenvalues for solving the
C     discrete-time algebraic Riccati equation (complex version of SB02OX).
C
C     ARGUMENTS
C
C     Input/Output Parameters
C
C     ZALPHA  (input) COMPLEX*16
C             The numerator of the current eigenvalue
C             considered.
C
C     ZBETA   (input) COMPLEX*16
C             The denominator of the current eigenvalue
C             considered.
C
C     METHOD
C
C     The function value ZB02OX is set to .TRUE. for a stable eigenvalue
C     (i.e., with modulus less than one) and to .FALSE., otherwise.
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
C     Supersedes Release 2.0 routine SB02CX by P. Van Dooren, Philips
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
C     .. Scalar Arguments ..
      COMPLEX*16         ZALPHA, ZBETA
C     .. Intrinsic Functions ..
      INTRINSIC          ABS
C     .. Executable Statements ..
C
      ZB02OX = ABS( ZALPHA ).LT.ABS( ZBETA )
C
      RETURN
C *** Last line of ZB02OX ***
      END
