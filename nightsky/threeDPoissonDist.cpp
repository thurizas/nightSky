#include "threeDPoissonDist.h"
#include "constants.h"
#include "common.h"
#include "logger.h"

#include <QString>

#include <cstdint>
#include <cmath>
#include <random>

#include <iostream>

/**********************************************************************************************************************
 * Function: ctor
 *
 * Abstract: creates the required structures for doing a 3D poisson sampline in a space.  The structures are described
 *           below:
 * 	         a. Choose a minimum distance \(r\) and a candidate limit \(k\) (often \(k = 30\)).
 *           b. Set the grid cell size to \(w = r / \sqrt{3}\) so each 3D cube cell holds at most one sample point (the 
 *              space diagonal of a cube of side \(r / \sqrt{3}\) is \(r\)).
 *           c. Create a 3D grid (or flattened 1D array) sized to your bounding box and initialize cells as empty (-1 
 *              or null).
 *
 * Input   : sz - [in] radius of the model space, in parsec.
 *           min -- [in] desired minimum separation of points in ly
 *           mpts -- [in] number of points to generate
 *           gen -- [in] constant reference to a std::mt19937 generator, used to generate random numbers.
 *
 * Returns :
 *
 * Written : () 
 *********************************************************************************************************************/
threeDPoissonDist::threeDPoissonDist(float_t sz, float_t min, uint32_t mpts, const std::mt19937& gen) : m_modelSize(sz), m_minDistance(min), m_maxPts(mpts), m_gen(gen)
{
 double_t size = 2 * m_modelSize * PC2LY;                                     // size of model space in ly
  double_t gridSize = m_minDistance/sqrt3;                                     // grid size
                   
  // TEST CODE - OVERRIDE PREVIOUS VALUES
  //size = 100; gridSize = 10;
  // END TEST CODE

  double_t cellsPerDimension = std::floor(size / gridSize);                    // number of cells on a side
  m_cellsPerDimension = static_cast<int32_t>(cellsPerDimension);       

  // calculate min and max allowable coordinates.  min is set to -m_model_Size 
  m_minCoord = { -0.5 * size, -0.5 * size, -0.5 * size };
  m_maxCoord = { m_minCoord.x + cellsPerDimension * gridSize, m_minCoord.y + cellsPerDimension * gridSize, m_minCoord.z + cellsPerDimension * gridSize };
  m_gridSize = { gridSize, gridSize, gridSize };
  
  m_nbrCells = cellsPerDimension * cellsPerDimension * cellsPerDimension;      // total number of cells

  //m_grid = new struct cell [m_nbrCells];                                       // allocate three dimensional grid
  m_grid.resize(m_nbrCells);

  if (m_pts.size() > 0) m_pts.clear();
  if (m_working.size() > 0) m_working.clear();

  // add primary to working set but not m_pts
  struct point3d  primary = { 0,0,0 };
  m_working.push_back(primary);
  updateGrid(primary);
  generatePoints();
}

threeDPoissonDist::~threeDPoissonDist()
{
  //if(nullptr != m_grid)
  //  delete[] m_grid;
}


/**********************************************************************************************************************
 * Function: getPoints
 *
 * Abstract: returns a vector of the set of points generated that meed the minimum distance constraint
 *
 * Input   : void 
 *
 * Returns : a reference to a std::vector<point3d> object containing the collection of points generated
 *
 * Written : () 
 **********************************************************************************************************************/
 std::vector<point3d>& threeDPoissonDist::getPoints()
{
  return m_pts;
}


 /*********************************************************************************************************************
  * Function: coordsToIndex
  *
  * Abstract: convers a three dimensional index into a 3D grid or array into a flat 1D index, assuming row-major form.
  *           In this application the grid is a cube, so all three dimensions are the same.  In practice, if the 
  *           dimensions are different the equation is:
  *              idx = k*N_i*N_j + i*N_j + j = (k*N_i + i)*N_j + j
  *           where N_i is the number of cells in the i-th dimensions
  *
  * Input   : r -- [in] the value of the first coordinate, sometimes refered to as i
  *           c -- [in] the value of the second coordinate, sometime refered to as j
  *           p -- [in] the value of the third coordinate, sometime refered to as k
  *
  * Returns : the corresponding one dimensional index as an int32_t.
  *
  * Written : Dec 2026 (gkhuber)
  ********************************************************************************************************************/
int32_t threeDPoissonDist::indicesToIndex(int32_t r, int32_t c, int32_t p)
{
  int32_t ndx = p*m_cellsPerDimension*m_cellsPerDimension + r*m_cellsPerDimension + c;
  return ndx;
}



/**********************************************************************************************************************
 * Function: indexToCoords
 *
 * Abstract: Convers a flat 1D index into an index into a three dimensional grid assuming tow-major form.  In this case
 *           the grid is a cube so the dimensions are the same.  In practice, if the dimensions are different the
 *           equationa are:
 *             page = \floor{index / (N_r*N_c)
 *             rem = index % (N_r*N_C)
 *             row = \floor{rem / N_c}
 *             col = rem % N_c
 *           where N_i is the number of cells in the i-th direction
 *
 * Input   : idx -- [in] the flat 1D index to convert
 *           r -- [out] the first index, sometimes represented by 'i'
 *           c -- [out] the second index, sometimes represented by 'j'
 *           p -- [out] the third indes, sometimes represented by 'k'
 *
 * Returns : void
 *
 * Written : Dec 2026 (gkhuber)
 *********************************************************************************************************************/
void threeDPoissonDist::indexToIndices(int32_t idx, int32_t& r, int32_t& c, int32_t& p)
{
  p = std::floor(idx / (m_cellsPerDimension * m_cellsPerDimension));
  
  int32_t rem = idx % (m_cellsPerDimension * m_cellsPerDimension);
  
  r = std::floor(rem / m_cellsPerDimension);
  c = rem % m_cellsPerDimension;
  
}


/**********************************************************************************************************************
 * Function: pointToGridRef
 *
 * Abstract: takes the cartesian coordinates of a point (x,y,z) and returns the flattened grid index.  The region of 
 *           space is [q_min,q_max] where q represent a generalize cartesian coordinate, and the number of cells along
 *           each dimension is q_cells.  If the cell widths are represented by \Delta_q then the equations can be 
 *           reduced as shown. The basic equations are:
 *  
 *              i = \floor{\frac{x - x_min}{x_max - x_min} * x_cells} = \floor{\frac{x - x_min){\Delta_x} 
 *              j = \floor{\frac{y - y_min}{y_max - y_min} * y_cells} = \floor{\frac{y - y_min){\Delta_y}
 *              k = \floot{\frac{z - z_min}{z_max - z_min} * z_cells} = \floor{\frac{z - z_min){\Delta_z}
 * 
 *           if an index increases as a coordinat decreases use the following form:
 * 
 *              \flootr\frac{q_max - q}{\Delta q}}
 * 
 *           we need to use this format due to setting up the grid using a screen/image format where row go top-to-bottom
 *           and pages for front to back.
 * 
 *           a point sitting on the maximum boundary will evaluate to the being in the q_cells which will be out of 
 *           bounds for zero based indexing.  
 *           Note that the x-coordinate defines the column while the z-coordinate defines the row and the y-coordinate 
 *           define the page.
 * 
 *      some test cases: (   x ,  y   ,   z  )   (row, col, pag)   flat index  notes
 *                       (x_min, y_max, z_max) = ( 0,   0,    0) = 0           top front left of unit cube
 *                       (x_min, y_min, z_max) = ( 0,   0,    P) = 900         top rear left of unit cube
 *                       (x_max, y_min, z_max) = ( 0,   C,    P) = 909         top rear right of unit cube
 *                       (x_max, y_max, z_max) = ( 0,   C,    0) = 9           top front right of unit cube
 *                       (x_max, y_max, z_min) = ( R,   C,    0) = 99          bottom front right of unit cube
 *                       (x_min, y_max, z_min) = ( R,   0,    0) = 90          bottom front left of unit cube
 *                       (x_min, y_min, z_min) = ( R,   0,    P) = 990         bottom rear left of unit cube
 *                       (x_max, y_min, z_min) = ( R,   C,    P) = 999         bottom rear right of unit cube
 * 
 *           note: to use these test cases, manually set   size = 100; gridSize = 10;
 * 
 * Input   : pt - constant reference to a struct point3d object.
 *
 * Returns : int32_t
 *
 * Written : Dec 2026 (gkhuber)
 *********************************************************************************************************************/
int32_t threeDPoissonDist::pointToGridRef(const struct point3d& pt)
{
  int32_t idx = -1;

  // insure the pt.x \in [x_min, x_max] pt.y \in [y_min, y_max] and pt.z \in [z_min,z_max
  if (((m_minCoord.x <= pt.x) && (pt.x <= m_maxCoord.x)) &&
      ((m_minCoord.y <= pt.y) && (pt.y <= m_maxCoord.y)) &&
      ((m_minCoord.z <= pt.z) && (pt.z <= m_maxCoord.z)))
  {
    int row = std::floor((m_maxCoord.z - pt.z) / m_gridSize.z);   //  defines row
    int col = std::floor((pt.x - m_minCoord.x) / m_gridSize.y);   //  defines col
    int page = std::floor((m_maxCoord.y - pt.y) / m_gridSize.y);  //  define page

    // handle boundary conditions, q = min(max(q,0), q_cells - 1)
    row = std::min(std::max(row, 0), m_cellsPerDimension - 1);
    col = std::min(std::max(col, 0), m_cellsPerDimension - 1);
    page = std::min(std::max(page, 0), m_cellsPerDimension - 1);

    idx = indicesToIndex(row, col, page);                              // calculate the flattened index
  }

  return idx;
}


/**********************************************************************************************************************
 * Function: updateGrid
 *
 * Abstract:
 *
 * Input   :
 *
 * Returns : void
 *
 * Written : Dec 2026 (gkhuber)
 *********************************************************************************************************************/
void threeDPoissonDist::updateGrid(const struct point3d& point)
{
  int32_t idx = pointToGridRef(point);

  if ((idx >= 0) && (idx < m_nbrCells))
  {
    m_grid[idx].occupied = true;
    m_grid[idx].pt = { point.x, point.y, point.z };
  }
}



/**********************************************************************************************************************
 * Function: generatePoints
 *
 * Abstract:
 *
 * Input   :
 *
 * Returns : void
 *
 * Written : Dec 2026 (gkhuber)
 *********************************************************************************************************************/
bool threeDPoissonDist::generatePoints()
{
  bool ret = false;

  std::uniform_real_distribution<double_t>   locDist(m_minCoord.x, m_maxCoord.x);
  std::uniform_real_distribution<double_t>   radiusDist(m_minDistance, 2 * m_minDistance);
  std::uniform_real_distribution<double_t>   polarDist(0, PI);
  std::uniform_real_distribution<double_t>   azimutalDist(0, 2 * PI);

  // test cases
  //double minX = m_minCoord.x < 0 ? m_minCoord.x + 0.5 * m_gridSize.x : m_minCoord.x - 0.5 * m_gridSize.x;
  //double maxX = m_maxCoord.x < 0 ? m_maxCoord.x + 0.5 * m_gridSize.x : m_maxCoord.x - 0.5 * m_gridSize.x;
  //double minY = m_minCoord.y < 0 ? m_minCoord.y + 0.5 * m_gridSize.y : m_minCoord.y - 0.5 * m_gridSize.y;
  //double maxY = m_maxCoord.y < 0 ? m_maxCoord.y + 0.5 * m_gridSize.y : m_maxCoord.y - 0.5 * m_gridSize.y;
  //double minZ = m_minCoord.z < 0 ? m_minCoord.z + 0.5 * m_gridSize.z : m_minCoord.z - 0.5 * m_gridSize.z;
  //double maxZ = m_maxCoord.z < 0 ? m_maxCoord.z + 0.5 * m_gridSize.z : m_maxCoord.z - 0.5 * m_gridSize.z;
  //                                                                                
  //std::cout << "top front left corner    (  0):" << pointToGridRef(struct point3d(minX, maxY, maxZ)) << std::endl;
  //std::cout << "top rear left corner     (900):" << pointToGridRef(struct point3d(minX, minY, maxZ)) << std::endl;
  //std::cout << "top rear right corner    (909):" << pointToGridRef(struct point3d(maxX, minY, maxZ)) << std::endl;
  //std::cout << "top front right corner   (  9):" << pointToGridRef(struct point3d(maxX, maxY, maxZ)) << std::endl;

  //std::cout << "bottom front right corner( 99):" << pointToGridRef(struct point3d(maxX, maxY, minZ)) << std::endl;
  //std::cout << "bottom front left corner ( 90):" << pointToGridRef(struct point3d(minX, maxY, minZ)) << std::endl;
  //std::cout << "bottom rear left corner  (990):" << pointToGridRef(struct point3d(minX, minY, minZ)) << std::endl;
  //std::cout << "bottom rear right corner (999):" << pointToGridRef(struct point3d(maxX, minY, minZ)) << std::endl;

  // generate the first random star
  double_t x, y, z;
  do
  {
    x = locDist(m_gen);
    y = locDist(m_gen);
    z = locDist(m_gen);
  } while (std::sqrt(x * x + y * y + z * z) < m_minDistance);

  struct point3d pt = { x, y, z };
  m_pts.push_back(pt);
  m_working.push_back(pt);
  updateGrid(pt);

  //while((m_working.size() != 0) && (m_pts.size() < m_maxPts))
  while(m_working.size() != 0)
  {
    if (m_pts.size() > 0 && m_pts.size() % 200 == 0)
    {
      QString strStatus = QString("calculating location of %1 stars").arg(m_pts.size());
      CLogger::getInstance()->outMsg(0, CLogger::level::NOTICE, "%s", strStatus.toStdString().c_str());
      
      //m_statusbar->showMessage(strStatus);
      //QEventLoop   evtLoop(this);
      //evtLoop.processEvents(QEventLoop::ExcludeUserInputEvents);
      //CLogger::getInstance()->outMsg(0, CLogger::level::NOTICE, "generated %d/%d locations", m_pts.size(), m_maxPts);
    }

    std::uniform_int_distribution<size_t>  intDist(0, m_working.size() - 1);

    size_t workingIdx = intDist(m_gen);                         // grab a random point from m_working

    int tries = 0;
    bool placed = false;
    while (tries <= m_maxAttempts)                              // while attemps less than max attempts
    {
      double_t theta = polarDist(m_gen);                        // pick a random (r, theta, phi) offset
      double_t phi = azimutalDist(m_gen);
      double_t radius = radiusDist(m_gen);

      struct point3d trialPt({ m_working[workingIdx].x + radius * std::sin(theta) * std::cos(phi),
                               m_working[workingIdx].y + radius * std::sin(theta) * std::sin(phi),
                               m_working[workingIdx].z + radius * std::cos(theta) });

      // TODO : if point is in empty cell, check for validity
      int32_t gridIdx = pointToGridRef(trialPt);
      if (gridIdx != -1 && !m_grid[gridIdx].occupied)
      {
        if ((placed = isValid(trialPt)))
        {
          updateGrid(trialPt);
          m_pts.push_back(trialPt);
          m_working.push_back(trialPt);
          break;
        }
        else
        {
          tries++;
          continue;
        }
      }
      else
      {
        tries++;
        continue;
      }
    }                                           // keep trying while tries < max tries

    if (!placed && tries > m_maxAttempts)       // failed to place a nw point, remove point from working set 
    {
      m_working.erase(m_working.begin() + workingIdx);
    }
  }                                             // iterate while m_pts.size less than max points and m_working not empty

  CLogger::getInstance()->outMsg(0, CLogger::level::NOTICE, "generation loop finished, have %d/%d locations", m_pts.size(), m_maxPts);
  if (m_pts.size() == m_maxPts) ret = true;

  return ret;
}



/**********************************************************************************************************************
 * Function: isValid
 *
 * Abstract:
 *
 * Input   :
 *
 * Returns : bool
 *
 * Written : Dec 2026 (gkhuber)
 *********************************************************************************************************************/
bool threeDPoissonDist::isValid(const struct point3d& pt)
{
  bool ret = true;

  int32_t trgtRow;
  int32_t trgtCol;
  int32_t trgtPag;

  // convert a cartesian coordinate (x,y,z) into a grid reference (row, col, page)
  indexToIndices(pointToGridRef(pt), trgtRow, trgtCol, trgtPag);

  for (int32_t row = trgtRow - 5; (ret && row < trgtRow + 5) ; row++)
  {
    if ((row < 0) || (row > m_cellsPerDimension - 1)) continue;

    for (int32_t col = trgtCol - 5; (ret && col < trgtCol + 5); col++)
    {
      if ((col < 0) || (col > m_cellsPerDimension - 1)) continue;

      for (int32_t pag = trgtPag - 5; (ret && pag < trgtPag + 5); pag++)
      {

        if (((pag < 0) || (pag > m_cellsPerDimension - 1))) continue;

        size_t idx = indicesToIndex(trgtRow, trgtCol, trgtPag);

        if (!m_grid[idx].occupied)                   // cell is empty - move to next target
          continue;
        else                                         // cell is occcupied - check distance beteen test point and target
        {
          double_t dist = std::sqrt((pt.x - m_grid[idx].pt.x) * (pt.x - m_grid[idx].pt.x) +
                                    (pt.y - m_grid[idx].pt.y) * (pt.y - m_grid[idx].pt.y) +
                                    (pt.z - m_grid[idx].pt.z) * (pt.z - m_grid[idx].pt.z));

          if (dist < m_minDistance)                  // if not check distance between test point and existing point
          {
            ret = false;                             // min distance constraint not satisfied... set return value
          }
        }
      }
    }
  }

  return ret;
}


