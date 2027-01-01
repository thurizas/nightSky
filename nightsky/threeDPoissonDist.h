#pragma once
/************************************************************************************************************
 * class   : threeDPoissonDist
 *
 * Abstract: This class implements a three-dimensional Poisson sampling in a region of space.  We assume a 
 *           cubic region of space and then down-select to the inscribed spherical space if necessary.  The 
 *           algorightm is;
 * 
 *           1. Set up the grid
 *              - Choose a minimum distance, r, and a candidate limit, k.  (Often k = 30).
 *              - Set the grid cell size to w = r/ \sqrt{3} so each 3D cube cell holds at most one sample 
 *                point (the space diagonal of a cube of side, r/\sqrt(3), is r.
 *              - create a 3D grid (or flattened 1D array sized to your bounding box and initialize cells as 
 *                empty (-1 or null).
 *           2. Seed the first point:
 *              - pick a random initial point, p_0, inside you 3D domain.
 *              - write p_0 into its grid cell and push it onto an active list.
 *           3. Grow around active points:
 *              - while the active list is not empty, pick a random active point, x_i.
 *              - generate up to, k, candidate points uniformly inside the 3D spherical shell (annulus) 
 *                between radius r and 2r around x_i.
 *           4. Validate and insert
 *              - For each candidate, check that it lies inside the 3D domain bounds.
 *              - Check the the cell that contains the point is empty
 *              - Check distance against existing points in nearby grid cells (around a 5 \times 5 \times 5 
 *                neighborhood).
 *		            if any existing point is closer than r, reject the candidate.
 *              - If valid, store the candidate in teh grid and append it to the output list, and add it to 
 *                the active list.
 *              - If all k attempts around x_i fail, remove x_i from the active list.
 *
 *           References & Implementations
 *             - Robert Bridson's Fast Poisson Disk Sampling paper for the original dimension-general 
 *               algorithm (https://www.cs.ubc.ca/~rbridson/docs/bridson-siggraph07-poissondisk.pdf).
 *             - SciPy PoissonDisk documentation for an existing Python QMC implementation across dimensions.
 *             - Hanbollar's Poisson-Disk-Sampler repository for 3D mesh and grid sampling code
 *               (https://github.com/hanbollar/Poisson-Disk-Sampler).
 *             - Cem Yuksel's cyCodeBase Poisson Disk Sampling for sample elimination, volumes, and surfaces
 *               (https://www.cemyuksel.com/cyCodeBase/soln/poisson_disk_sampling.html).
 * 
 * inherits: none
 *
 * Funcions:
 *
 * Written : Dec 2027 (gkhuber)
 ***********************************************************************************************************/

/*

*/
#include "constants.h"
#include "common.h"

#include <cstdint>
#include <cmath>
#include <random>

#include <vector>

struct cell
{
	bool           occupied = false;
	struct point3d pt = { NAN, NAN, NAN };
};

class QWidget;

class threeDPoissonDist
{
public:
  threeDPoissonDist(float_t, float_t, uint32_t, const std::mt19937&, QWidget*);
	~threeDPoissonDist();

	void setMaxAttempts(uint32_t max) { m_maxAttempts = max; }

  std::vector<point3d>& getPoints();


private:
	std::mt19937   m_gen;
	double_t       m_modelSize;
	struct point3d m_minCoord;
	struct point3d m_maxCoord;
	struct point3d m_gridSize;
	double_t       m_minDistance;
	uint32_t       m_maxPts;
	int32_t        m_maxAttempts = 30;
	int32_t        m_cellsPerDimension;
	size_t         m_nbrCells;
	QWidget*       m_parent;

	std::vector<struct cell> m_grid;
	std::vector<point3d>     m_pts;
	std::vector<point3d>     m_working;

	bool generatePoints();

	int32_t indicesToIndex(int32_t, int32_t, int32_t);
	void    indexToIndices(int32_t, int32_t&, int32_t&, int32_t&);
	int32_t pointToGridRef(const struct point3d&);

	void updateGrid(const struct point3d&);
	bool isValid(const struct point3d&);
};

