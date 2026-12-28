#include <cstdlib>
#include <math.h>

#include "Star.h"
#include "constants.h"
#include "common.h"
#include "CadLib.h"                       // for dxf export support
#include "Projection.h"

#include <map> 
#include <QGraphicsScene>
#include <QDataStream>
#include <QFile>
#include <QDebug>

#include <iostream>


CStar::CStar(void) : m_x(0), m_y(0), m_z(0), m_type(1), m_mass(0), m_radius(0), m_lum(1), m_temp(0)
{

}


CStar::CStar(float x, float y, float z) : m_x(x), m_y(y), m_z(z), m_type(1), m_mass(0), m_radius(0), m_lum(1), m_temp(0)
{

}


CStar::~CStar(void)
{
}


/*
 *   Temperature, T = (L/R^2)^{0.25}
 * step 1 -- determine star classification. table of types (main sequence stars from https://www.youtube.com/watch?v=hG1of0MroM8
 * 
 *   class | frequence  |  mass        |range         |  color         | notes
 *     O   |  0.00003   |  \ge 16      |    1 -    1  | 155, 176, 255  | slight underestimate of type O stars
 *     B   |  0.13000   |  2.1 - 16    |    2 -   15  | 170, 191, 255  |
 *     A   |  0.60000   |  1.40 - 2.10 |  16 -   76   | 202, 215, 255  |
 *     F   |  3.00000   |  1.04 - 1.40 |  300 -  377  | 248, 247, 255  |
 *     G   |  7.60000   |  0.80 - 1.04 |  760 - 1138  | 255, 244, 234  |
 *     K   | 12.10000   |  0.45 - 0.80 | 1210 - 2349  | 255, 210, 161  |
 *     M   | 76.45000   |  0.08 - 0.45 | 7645 - 9995  | 255, 204, 111  |
 * 
 * step 2 -- determine the star mass from above table, use a linear approximation to select from range
 *           mass is in range [0.45, 17]
 *
 * step 3 -- generate radius, R = M^{0.5} is M \ge M_{sol} else R = M^{0.8} if M < M_{sol}
 *           radius is in range [0.528, 4.123]  
 *
 * step 4 - generate luminosity, L = M^{3.5}
 *          luminosity is in range [0.0611, 20.256]
 * 
 * step 5 - calculate the effective temperature T = (L/R^2)^{0.25}
 * 
 * in addition to these main sequence stars there will be 96 white dwarfs and 4 giant per 1000 stars
 */
const int types[] = {1,15,76,377,1138,2349,9995};
const float mass[] = {17, 16, 16, 2.1, 2.1, 1.4, 1.4, 1.04, 1.04, 0.80, 0.80, 0.45, 0.45, 0.08};   // (max, min) for each stellar type... O->0,1 B->2,3 A->4,5 F->6,7 G->8,9 K->10,11 M->12,13


void CStar::draw(CProjection* pproj, CDxfFileWrite* pdxffile)
{
    std::pair<int, int>  loc = pproj->convert(lat(),lon());       // x,y coordinates of center point.

    double radius = 10.0;

    if (m_effLum <= 0.001)
        radius = radius * scale[0];
    else if (m_effLum <= 0.01)
        radius = radius * scale[1];
    else if (m_effLum <= 0.1)
        radius = radius * scale[2];
    else if (m_effLum <= 1.00)
        radius = radius * scale[3];
    else if (m_effLum <= 10.00)
        radius = radius * scale[4];
    else if (m_effLum <= 100)
        radius = radius * scale[5];
    else if (m_effLum <= 1000)
        radius = radius * scale[6];
    else
        radius = radius * scale[7];

    pdxffile->Circle(loc.first, loc.second, radius);

}


/**********************************************************************************************************************
 * Function: draw()
 *
 * Abstract: This function takes care of drawing a single star on the output device.  In this function we modify the 
 *           color of the visual (see the colors define in in this file) as well as the size of the object.  We draw
 *           each star as an ellipse object (with a square bounding box), and base the size of on logarithm of the 
 *           effective luminosity.  The value ofthe log is bucketed into ten bins:
 *
 *                  min       max    count   factor
 *                 -1.02	 -0.159     485     0.25
 *                 -0.159   0.700    2066     0.50
 *                  0.700 	1.561     906     0.75
 *                  1.561   2.421     559     1.00
 *                  2.421   3.282     246     1.25
 *                  3.282   4.142      35     1.50
 *                  4.142   5.003       8     1.75
 *                  5.003   5.863       3     2.00
 *                  5.863   6.724       3     2.50
 *                  6.724   7.584       2     3.00
 * 
 *           The factor is how much we scale the bounding box defining the ellipse objec
 *
 * Input   : CProjection* -- [in] pointer to the projection being used pproj
             QGraphicsScene* -- [in] pointer to the output surface, in this case a QGraphicScene object
 *
 * Returns : void
 *
 * Written : GKHuber Nov 2021 
 * Modified: Dec 2026 (gkhuber) update to use effective luminosity, modified scaling factor for aesthetic reasons 
 **********************************************************************************************************************/
void CStar::draw(CProjection* pproj, QGraphicsScene* pscene)
{
    QPen    pen(Qt::white, 1, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin);
    QBrush  brush(Qt::white, Qt::SolidPattern);
    QColor* pColor;

    std::pair<int, int>  loc = pproj->convert(lat(), lon());                // x,y coordinates of center point.

    // set brush color based on type...
    switch (m_type)
    {
    case 0:  // O
        pColor = new QColor(155, 176, 255);
        break;
    case 1:  // B
        pColor = new QColor(170, 191, 255);
        break;
    case 2: // A
        pColor = new QColor(202, 215, 255);
        break;
    case 3: // F
        pColor = new QColor(248, 247, 255);
        break;
    case 4: // G
        pColor = new QColor(255, 244, 234);
        break;
    case 5: // K
        pColor = new QColor(255, 210, 161);
        break;
    case 6: // M
        pColor = new QColor(255, 204, 111);
        break;
    default:
        pColor = new QColor(Qt::white);
    }

    brush.setColor(*pColor);
    pen.setColor(*pColor);

    double_t llum = std::log(m_effLum);

    float fScale;
    if (llum <= -0.16) fScale = 0.25;
    else if ((-0.16 < llum) && (llum <= 0.70)) fScale = 0.50;
    else if ((0.70 < llum) && (llum <= 1.56)) fScale = 0.75;
    else if ((1.56 < llum) && (llum <= 2.42)) fScale = 1.00;
    else if ((2.42 < llum) && (llum <= 3.28)) fScale = 1.25;
    else if ((3.28 < llum) && (llum <= 4.14)) fScale = 1.50;
    else if ((4.14 < llum) && (llum <= 5.00)) fScale = 1.75;
    else if ((5.00 < llum) && (llum <= 5.86)) fScale = 2.00;
    else if ((5.86 < llum) && (llum <= 6.72)) fScale = 2.50;
    else if (6.72 < llum) fScale = 3.0;

    QPointF tl(-0.5*fScale + loc.first, 0.5 * fScale + loc.second);                                // top left of unit square
    QPointF br(0.5 * fScale + loc.first, -0.5 * fScale + loc.second);                              // bottom right of unit square

    QRectF   rect(tl, br);
    pscene->addEllipse(rect,pen, brush);
    
    delete pColor;
}



/**********************************************************************************************************************
* function  : serialize
*
* abstract  : writes star data out to a file, the data is written out in binay form.  In addition to the values calcuated
*             in this class, the index of the star is also printed out.
*
* parameters: pofile -- [in] ndx, index of the star in the collection 
*                       [in/out] pofile, pointer to the file stream to use for archiving.
*
* retuns    : void
*
* written   : GKHuber Dec 2021
**********************************************************************************************************************/
void CStar::serialize(int ndx, std::ofstream* pofile)
{
    struct star temp;

    temp.star_ndx = ndx;
    temp.star_radius = std::sqrt(m_x * m_x + m_y* m_y + m_z * m_z);
    temp.star_theta = m_lon;
    temp.star_phi = m_lat;
    temp.star_mass = m_mass;
    temp.star_type = m_type;

    pofile->write((char*)&temp, sizeof(struct star));
}



/**********************************************************************************************************************
* function  : operator<<
*
* abstract  : this is the overloaded stream insertion operator, used for seralizing an object of type CStar to an ouptut
*             stream.  This prints out necessary information in a comma separated list, we have the following fields
*                 radius    - 8 digits max (8.5)                    9
*                 latitude  - 8 digits max (8.5)                    9
*                 longitude - 8 digits max (8.5)                    9
*                 type      - 1 digit  max                          9
*                 mass      - 6 digits max  (6.4)                   7   (48 + 6 + 1 -- numbers/commas/end of line = 55)
*             this is useful for debugging and checking values.
*
* parameters: os --[in] constant reference to the output stream that we are using
* 
* retuns    : reference to the output stream
* 
* written   : GKHuber Dec 2021
**********************************************************************************************************************/
std::ostream& operator<<(std::ostream& os, const CStar& star)
{
    char msg[55];

    // need to do some type casting to shut-up errors.
    float r = const_cast<CStar&>(star).dist();
    float t = const_cast<CStar&>(star).lat();
    float p = const_cast<CStar&>(star).lon();
    int ty = const_cast<CStar&>(star).type();
    float m = const_cast<CStar&>(star).mass();

    memset((void*)msg, '\0', 55);                  
    sprintf(msg, "%8.5f,%8.5f,%8.5f,%1d,%6.4f\n", r, t, p, ty, m);

    os << msg;

    return os;
}



