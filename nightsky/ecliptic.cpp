#include "ecliptic.h"
#include "constants.h"
#include "common.h"
#include "CadLib.h"                       // for dxf export support
#include "Projection.h"

#include <QGraphicsScene>
#include <QPainterPath>

#include <array>
#include <iostream>




ecliptic::ecliptic(double_t a , double_t e , double_t O, double_t i, double_t o, double_t t, int32_t r) 
  : m_semiMajor(a), m_ecc(e),m_RAAN(O),m_inclin(i), m_argPeriapsis(o), m_obliq(t),m_projR(r)
{

  generateOrbitalPath();
}

ecliptic::~ecliptic()
{


}

/**********************************************************************************************************************
 * Function: draw
 *
 * Abstract: draws the ecliptic path on the 2D-map.  The 2D-map has the 0\circ line coincident with the heliocentric 
 *           plane.  Thus the ecliptic line should have the same inclination as the orbital plane and it should cross
 *           the 0\circ line at \Omega and \descnode
 *
 * Input   :
 *
 * Returns :
 *
 * Written : () 
 *********************************************************************************************************************/
void ecliptic::draw(CProjection* pproj, QGraphicsScene* pScene)
{
  // set up a pen for the ecliptic line, we want a black pen 
  QPen   pen(Qt::black, 3, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin);
  QBrush brush(Qt::NoBrush);

  QPainterPath  ppath;

  struct point2d orig = orbitPts[0];
  std::pair<int32_t, int32_t> o = pproj->convert(orig.lat,orig.lon);
  ppath.moveTo(o.first, o.second);

  for (int ndx = 1; ndx < orbitPts.size(); ndx++)               
  {
    orig = orbitPts[ndx];        // contains lat,lon in radians
    o = pproj->convert(orig.lat, orig.lon);
    ppath.lineTo(QPointF(o.first, o.second));
  }

  QPainterPathStroker stroker;
  stroker.setWidth(6.0);
  stroker.setCapStyle(Qt::RoundCap);
  stroker.setJoinStyle(Qt::RoundJoin);

  QPainterPath outlinePath = stroker.createStroke(ppath).simplified();

  pScene->addPath(outlinePath, pen, brush);
}

void draw(CProjection* pproj, CDxfFileWrite* pdxffile)
{

}

/**********************************************************************************************************************
 * Function: generateOrbitalPath
 *
 * Abstract: the orbital path in heliocentric reference frame by first calculating the radial distance, r, from the sun
 *           to the planet by:
 *           
 *            r = \frac{a*(1-e^2)}{(1 + e\cos(\nu))}
 * 
 *           next the radial distance is transformed into the heliocentric coordinates:
 * 
 *           x = r\bigg[\cos(\Omega)\cos(\omega + \nu) - \sin(\Omega)\sin(\omega + \nu)\cos(i)\bigg]
 *           y = r\bigg[\sin(\Omega)\cos(\omega + \nu) + \cos(\Omega)\sin(\omega + \nu)\cos(i)\bigg]
 *           z = r\sin(\omega + \nu)\sin(i)
 * 
 * 
 *
 *           where:
 *              a is the semi-major axis (in AU), passed in to the constructor (m_semiMajor)
 *              e is the eccentricity, passed in to the constructor (m_ecc)
 *              i is the orbit inclination (in radians), passed in via the constructor (m_inclin)
 *              \Omega is the longitude of the ascending node (in radians), passed in vis the constructor (m_RAAN)
 *              \omega is the argument of periapsis (in radians), passed in via the constructor (m_argPeriapsis)
 *              \nu is the true anomaly (in radians)
 * 
 *          The three anomalies are 
 *            - mean anomaly,M:  M = nt where n = \sqrt{\frac{\mu}{a^3}}  and \mu = GM_{\odot}
 *            - eccentric anomaly,E : M = E - e*\sin(E).  will need to use numerical methods like Newton's method
 *            - true anomaly, \nu :
 * 
 *                 \tan{\frac{\nu}{2}} = \sqrt{\frac{1+e}{1-e}}\tac{\frac{E}{2}
 * 
 * 
 *          Test-data: Earth using the following a = 1.00000011 AU; e = 0.0167  ; i = 0.12654 rad; 
                                                 \Omega = 0.19654 rad; \omega = 1.99334 rad; M = 135.27\circ 
 * 
******************************************************************************* *******************************************************************************
 Date__(UT)__HR:MN     R.A._____(ICRF)_____DEC  hEcl-Lon hEcl-Lat        TDB-UT  Date__(UT)__HR:MN     R.A._____(ICRF)_____DEC  hEcl-Lon hEcl-Lat        TDB-UT
******************************************************************************* *******************************************************************************
 2027-Jan-01 00:00     06 43 15.30 +23 03 48.9   99.9402  -0.0033     69.183917 2027-Jul-05 00:00     18 53 54.67 -22 51 26.9  282.4018   0.0034     69.184009
 2027-Jan-06 00:00     07 05 16.85 +22 35 17.3  105.0374  -0.0032     69.184062 2027-Jul-10 00:00     19 14 26.75 -22 19 59.7  287.1701   0.0035     69.183871
 2027-Jan-11 00:00     07 27 07.56 +21 55 35.0  110.1346  -0.0033     69.184206 2027-Jul-15 00:00     19 34 48.00 -21 38 56.6  291.9375   0.0034     69.183732
 2027-Jan-16 00:00     07 48 43.83 +21 05 12.4  115.2290  -0.0033     69.184348 2027-Jul-20 00:00     19 54 56.70 -20 48 41.5  296.7058   0.0031     69.183595
 2027-Jan-21 00:00     08 10 02.86 +20 04 46.6  120.3184  -0.0030     69.184486 2027-Jul-25 00:00     20 14 51.82 -19 49 40.6  301.4778   0.0028     69.183461
 2027-Jan-26 00:00     08 31 03.05 +18 54 58.5  125.4027  -0.0027     69.184619 2027-Jul-30 00:00     20 34 32.69 -18 42 23.3  306.2557   0.0026     69.183332
 2027-Jan-31 00:00     08 51 43.75 +17 36 30.8  130.4828  -0.0024     69.184749 2027-Aug-04 00:00     20 53 58.79 -17 27 23.1  311.0405   0.0026     69.183209
 2027-Feb-05 00:00     09 12 04.48 +16 10 11.1  135.5577  -0.0022     69.184875 2027-Aug-09 00:00     21 13 09.63 -16 05 19.0  315.8308   0.0025     69.183091
 2027-Feb-10 00:00     09 32 05.12 +14 36 51.6  140.6253  -0.0021     69.184994 2027-Aug-14 00:00     21 32 05.46 -14 36 50.0  320.6267   0.0021     69.182978
 2027-Feb-15 00:00     09 51 46.00 +12 57 26.5  145.6827  -0.0019     69.185105 2027-Aug-19 00:00     21 50 47.39 -13 02 33.7  325.4299   0.0017     69.182871
 2027-Feb-20 00:00     10 11 08.16 +11 12 49.5  150.7283  -0.0015     69.185205 2027-Aug-24 00:00     22 09 17.02 -11 23 06.8  330.2429   0.0014     69.182773
 2027-Feb-25 00:00     10 30 13.53 +09 23 50.1  155.7625  -0.0010     69.185296 2027-Aug-29 00:00     22 27 36.20 -09 39 07.0  335.0677   0.0012     69.182685
 2027-Mar-02 00:00     10 49 04.44 +07 31 15.9  160.7866  -0.0007     69.185378 2027-Sep-03 00:00     22 45 46.65 -07 51 15.1  339.9046   0.0011     69.182608
 2027-Mar-07 00:00     11 07 43.12 +05 35 56.8  165.8001  -0.0006     69.185452 2027-Sep-08 00:00     23 03 49.95 -06 00 15.1  344.7521   0.0008     69.182539
 2027-Mar-12 00:00     11 26 11.65 +03 38 43.8  170.8011  -0.0004     69.185514 2027-Sep-13 00:00     23 21 48.18 -04 06 48.8  349.6100   0.0003     69.182480
 2027-Mar-17 00:00     11 44 32.13 +01 40 27.8  175.7874  -0.0000     69.185564 2027-Sep-18 00:00     23 39 43.87 -02 11 35.2  354.4797  -0.0001     69.182432
 2027-Mar-22 00:00     12 02 46.97 -00 18 04.0  180.7581   0.0005     69.185601 2027-Sep-23 00:00     23 57 39.84 -00 15 13.0  359.3633  -0.0004     69.182395
 2027-Mar-27 00:00     12 20 59.05 -02 16 09.0  185.7145   0.0008     69.185625 2027-Sep-28 00:00     00 15 38.90 +01 41 37.3    4.2625  -0.0005     69.182371
 2027-Apr-01 00:00     12 39 11.27 -04 13 05.0  190.6583   0.0010     69.185639 2027-Oct-03 00:00     00 33 43.42 +03 38 10.9    9.1765  -0.0008     69.182361
 2027-Apr-06 00:00     12 57 26.13 -06 08 07.9  195.5894   0.0012     69.185642 2027-Oct-08 00:00     00 51 55.49 +05 33 40.4   14.1035  -0.0012     69.182361
 2027-Apr-11 00:00     13 15 45.74 -08 00 31.9  200.5068   0.0014     69.185632 2027-Oct-13 00:00     01 10 17.45 +07 27 20.4   19.0429  -0.0016     69.182373
 2027-Apr-16 00:00     13 34 11.86 -09 49 31.3  205.4087   0.0019     69.185610 2027-Oct-18 00:00     01 28 51.85 +09 18 26.7   23.9956  -0.0019     69.182395
 2027-Apr-21 00:00     13 52 46.43 -11 34 24.6  210.2952   0.0023     69.185574 2027-Oct-23 00:00     01 47 41.33 +11 06 14.2   28.9632  -0.0021     69.182431
 2027-Apr-26 00:00     14 11 31.58 -13 14 32.9  215.1683   0.0025     69.185527 2027-Oct-28 00:00     02 06 48.14 +12 49 55.0   33.9467  -0.0022     69.182480
 2027-May-01 00:00     14 30 29.15 -14 49 16.7  220.0300   0.0025     69.185469 2027-Nov-02 00:00     02 26 13.73 +14 28 36.8   38.9443  -0.0024     69.182541
 2027-May-06 00:00     14 49 40.33 -16 17 55.1  224.8809   0.0026     69.185403 2027-Nov-07 00:00     02 45 59.02 +16 01 27.0   43.9537  -0.0028     69.182612
 2027-May-11 00:00     15 09 05.53 -17 39 46.6  229.7203   0.0029     69.185326 2027-Nov-12 00:00     03 06 04.71 +17 27 35.3   48.9738  -0.0031     69.182692
 2027-May-16 00:00     15 28 44.60 -18 54 12.3  234.5470   0.0032     69.185239 2027-Nov-17 00:00     03 26 31.37 +18 46 13.5   54.0050  -0.0032     69.182781
 2027-May-21 00:00     15 48 37.38 -20 00 38.1  239.3618   0.0034     69.185141 2027-Nov-22 00:00     03 47 19.22 +19 56 34.3   59.0484  -0.0032     69.182881
 2027-May-26 00:00     16 08 43.62 -20 58 32.7  244.1674   0.0034     69.185036 2027-Nov-27 00:00     04 08 27.56 +20 57 50.7   64.1038  -0.0033     69.182991
 2027-May-31 00:00     16 29 02.51 -21 47 26.8  248.9659   0.0034     69.184924 2027-Dec-02 00:00     04 29 54.39 +21 49 18.2   69.1690  -0.0035     69.183109
 2027-Jun-05 00:00     16 49 32.42 -22 26 53.3  253.7585   0.0034     69.184807 2027-Dec-07 00:00     04 51 36.94 +22 30 18.5   74.2413  -0.0037     69.183233
 2027-Jun-10 00:00     17 10 10.84 -22 56 30.1  258.5443   0.0037     69.184684 2027-Dec-12 00:00     05 13 32.06 +23 00 20.8   79.3188  -0.0038     69.183361
 2027-Jun-15 00:00     17 30 54.83 -23 16 01.6  263.3226   0.0038     69.184555 2027-Dec-17 00:00     05 35 36.47 +23 19 01.9   84.4017  -0.0037     69.183494
 2027-Jun-20 00:00     17 51 41.76 -23 25 18.6  268.0951   0.0037     69.184420 2027-Dec-22 00:00     05 57 46.78 +23 26 05.3   89.4907  -0.0035     69.183632
 2027-Jun-25 00:00     18 12 29.16 -23 24 17.0  272.8645   0.0035     69.184283 2027-Dec-27 00:00     06 19 58.86 +23 21 22.7   94.5850  -0.0035     69.183775
 2027-Jun-30 00:00     18 33 14.42 -23 12 57.5  277.6330   0.0034     69.184146 
 * 
 *          reference:
 *                  https://www.planetary.org/articles/3380
 *                  https://orbital-mechanics.space/
 * 
 * Input   : 
 *
 * Returns :
 *
 * Written : () 
 *********************************************************************************************************************/
void ecliptic::generateOrbitalPath()
{
  double_t   b = m_semiMajor * std::sqrt(1 - m_ecc * m_ecc);
  double_t   omega = 1.99334;                    // TODO : replace with the real argument on periapsis.

  for (double_t nu = -PI; nu <= PI; nu += 1 * DEG2RAD)
  {
    double_t r = (m_semiMajor * (1 - m_ecc * m_ecc)) / (1 + m_ecc * std::cos(nu));

    double_t x = r * (std::cos(m_RAAN) * std::cos(omega + nu) - std::sin(m_RAAN) * std::sin(omega + nu) * std::cos(m_inclin));
    double_t y = r * (std::sin(m_RAAN) * std::cos(omega + nu) + std::cos(m_RAAN) * std::sin(omega + nu) * std::cos(m_inclin));
    double_t z = r * std::sin(omega + nu) * std::sin(m_inclin);

    double lat = PI / 2.0 - std::acos(z / r);
    double lon = std::atan2(y, x);

    orbitPts.push_back({lat, lon});
  }

  // NOTE: sort the points by lon.  N.B. this might cause problems in interupted projections, not sure.
  std::sort(orbitPts.begin(), orbitPts.end(), [](const struct point2d lhs, const struct point2d o) {return lhs.lon < o.lon; });
}



std::array<double_t, 16> ecliptic::mat4prod(std::array<double_t, 16> mat1, std::array<double_t, 16> mat2)
{
  std::array<double_t, 16> p{ 0 };

  auto  mkIdx = [](int32_t r, int32_t c)->int32_t { return r * 4 + c; };

  for (int32_t i = 0; i < 4; i++)
  {
    for (int32_t k = 0; k < 4; k++)
    {
      for (int32_t j = 0; j < 4; j++)
      {
        p[mkIdx(i, j)] += mat1[mkIdx(i, k)]*mat2[mkIdx(k, j)];
      }
    }
  }

  return p;
}



struct point4d ecliptic::matVecProd(std::array<double_t, 16> mat, struct point4d pt)
{
  struct point4d res { 0 };

  res.x =  mat[0] * pt.x +  mat[1] * pt.y +  mat[2] * pt.z +  mat[3] * pt.w;
  res.y =  mat[4] * pt.x +  mat[5] * pt.y +  mat[6] * pt.z +  mat[7] * pt.w;
  res.z =  mat[8] * pt.x +  mat[9] * pt.y + mat[10] * pt.z + mat[11] * pt.w;
  res.w = mat[12] * pt.x + mat[13] * pt.y + mat[14] * pt.z + mat[15] * pt.w;

  return res;

}


