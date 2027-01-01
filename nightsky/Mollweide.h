#pragma once
#include "projection.h"
/************************************************************************************************************
 * class   : CMollweide
 *
 * Abstract: This class implements the mollweide projection, converting from 3D-space to a two-dimensional 
 *           representation.  The following equation are used to convert from latitude and longitude to x and
 *           y coordinates that are used on the map.
 * 
 *                       R*2*sqrt(2)
 *                  x = ------------ (l - l_0)cos(t)                   -2R*sqrt(2) <= x <= 2R*sqrt(2)
 *                         PI
 *
 *                  y = R*sqrt(2)*sin(t)                              -R*sqrt(2) <= y <= R*sqrt(2)
 *
 *                  where 2*t + sin(2*t) = PI*sin(p)                  auxilliary equation.
 *
 *           where l is the longitude, l_0 is the central meridian, p is the latitude and R is radius of the
 *           globe (or projection surface that all stars are projected to) and t is an auxillary angle.
 *           The auxilliary equation can be solved by Newton-Raphson iteration.  If latitude is +/- pi/2  
 *           then t is +/- pi/2
 *             
 *              else     t_0 = lat (initial guess)
 *              t_{n+1} = t_n - ((2*t_n + sin(2*t_n) - pi*sin(lat))/(2 + 2*cos(2*t_n)))
 *
 * inherits: CProjection
 *
 * Funcions:
 *
 * Written : Dec 2027 (gkhuber)
 ***********************************************************************************************************/

class CMollweide : public CProjection
{
public:
    CMollweide(double_t);
    ~CMollweide(void);

    std::pair<int, int> convert(double_t, double_t);
    void drawGrid(CGrid*, QGraphicsScene*);
    void drawGrid(CGrid*, CDxfFileWrite* pdxffile);

private:
  double_t      m_fRadius;
  double_t      m_fCoeff;
  double_t      solveAux(double_t, double_t);
};

