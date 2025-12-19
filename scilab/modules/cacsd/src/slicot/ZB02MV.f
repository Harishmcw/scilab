      LOGICAL FUNCTION ZB02MV( ZEIG )
C
C     PURPOSE
C
C     To select the stable eigenvalues for solving the continuous-time
C     algebraic Riccati equation (complex version of SB02MV).
C
C     ARGUMENTS
C
C     Input/Output Parameters
C
C     ZEIG    (input) COMPLEX*16
C             The current eigenvalue considered.
C
C     METHOD
C
C     The function value ZB02MV is set to .TRUE. for a stable eigenvalue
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
C     V. Sima, Katholieke Univ. Leuven, Belgium, Aug. 1997.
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
C     .. Parameters ..
      DOUBLE PRECISION  ZERO
      PARAMETER         ( ZERO = 0.0D0 )
C     .. Scalar Arguments ..
      COMPLEX*16        ZEIG
C     .. Intrinsic Functions ..
      INTRINSIC         DREAL
C     .. Executable Statements ..
C
      ZB02MV = DREAL( ZEIG ).LT.ZERO
C
      RETURN
C *** Last line of ZB02MV ***
      END
