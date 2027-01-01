#pragma once
#include "projection.h"

/************************************************************************************************************
 * class   : COrthographic
 *
 * Abstract: This class define the mapping routine from three-dimensional space to an orthographic projection,
 *           i.e. a projection looking directly up to the north and south pole.  The projection equations are
 *           (where \lambda is the latitude and \phi is thelongitude) mapping the coordinates in to polar
 *           coordinates:
 * 
 *
 * inherits: none
 *
 * Funcions:
 *
 * Written : Dec 2027 (gkhuber)
 ***********************************************************************************************************/

class COrthographic : public CProjection
{
public:
    COrthographic(double_t);
    ~COrthographic(void);

    std::pair<int, int> convert(double_t, double_t);
    void drawGrid(CGrid*, QGraphicsScene*);
    void drawGrid(CGrid*, CDxfFileWrite* pdxffile);

private:
  double_t                  m_fRadius;
    std::vector<ppointT>   m_vecEquator;

    void calcEquator(int segs);
};
