/**
 * @file            stats.cpp
 * @author          your CWL
 * @description     Implementation of Stats functions
 *
 * THIS FILE WILL BE SUBMITTED
 **/

#include "stats.h"
#include "cs221util/RGBAPixel.h"
#include "cs221util/PNG.h"

Stats::Stats(PNG &im)
{
	/* Complete your implementation below */
	unsigned int w = im.width();
	unsigned int h = im.height();

	// WHY SHOULD I DO THIS FGS, LOWKEY THEY CANT EVEN DO THIS.
	sumRed.resize(w, vector<int64_t>(h, 0));
	sumGreen.resize(w, vector<int64_t>(h, 0));
	sumBlue.resize(w, vector<int64_t>(h, 0));
	sumsqRed.resize(w, vector<int64_t>(h, 0));
	sumsqGreen.resize(w, vector<int64_t>(h, 0));
	sumsqBlue.resize(w, vector<int64_t>(h, 0));

	privatePNG = im;

	// generate lookup table with getSum and repeat with getSumSq
	for (unsigned int i = 0; i < w; i++)
	{
		for (unsigned int j = 0; j < h; j++)
		{
			// STOP SEG FAULTS
			if (i < w && j < h)
			{
				sumRed[i][j] = GetSum('r', {i, j}, w, h);
				sumGreen[i][j] = GetSum('g', {i, j}, w, h);
				sumBlue[i][j] = GetSum('b', {i, j}, w, h);

				sumsqRed[i][j] = GetSumSq('r', {i, j}, w, h);
				sumsqGreen[i][j] = GetSumSq('g', {i, j}, w, h);
				sumsqBlue[i][j] = GetSumSq('b', {i, j}, w, h);
			}
		}
	}
}

int64_t Stats::GetSum(char channel, pair<int, int> ul, int w, int h)
{
	/* Replace the line below with your implementation */
	int64_t sumAtIndex = 0;
	// Handle edge cases when you are top & left of image only
	// w and h checks cuz of annoying warnings
	if (ul.first == 0 && ul.second == 0 && w > 0 && h > 0)
	{
		// top left of image so just return value at current point;
		if (channel == 'r')
		{
			sumAtIndex = privatePNG.getPixel(ul.first, ul.second)->r;
		}
		else if (channel == 'g')
		{
			sumAtIndex = privatePNG.getPixel(ul.first, ul.second)->g;
		}
		else
		{
			sumAtIndex = privatePNG.getPixel(ul.first, ul.second)->b;
		}
		return sumAtIndex;
	}
	else if (ul.first == 0)
	{
		// at left edge of image, so get column sum of first column
		if (channel == 'r')
		{
			int64_t prevSum = sumRed[0][ul.second - 1];
			sumAtIndex = prevSum + privatePNG.getPixel(0, ul.second)->r;
		}
		else if (channel == 'g')
		{
			int64_t prevSum = sumGreen[0][ul.second - 1];
			sumAtIndex = prevSum + privatePNG.getPixel(0, ul.second)->g;
		}
		else
		{
			int64_t prevSum = sumBlue[0][ul.second - 1];
			sumAtIndex = prevSum + privatePNG.getPixel(0, ul.second)->b;
		}
		return sumAtIndex;
	}
	else if (ul.second == 0)
	{
		// at top edge of image, so get row sum of first row
		if (channel == 'r')
		{
			int64_t prevSum = sumRed[ul.first - 1][0];
			sumAtIndex = prevSum + privatePNG.getPixel(ul.first, 0)->r;
		}
		else if (channel == 'g')
		{
			int64_t prevSum = sumGreen[ul.first - 1][0];
			sumAtIndex = prevSum + privatePNG.getPixel(ul.first, 0)->g;
		}
		else
		{
			int64_t prevSum = sumBlue[ul.first - 1][0];
			sumAtIndex = prevSum + privatePNG.getPixel(ul.first, 0)->b;
		}
		return sumAtIndex;
	}
	else
	{
		int64_t a = 0;
		int64_t A = 0;
		int64_t B = 0;
		if (channel == 'r')
		{
			a = sumRed[ul.first - 1][ul.second - 1];
			A = sumRed[ul.first - 1][ul.second];
			B = sumRed[ul.first][ul.second - 1];
			sumAtIndex = A + B - a + privatePNG.getPixel(ul.first, ul.second)->r;
		}
		else if (channel == 'g')
		{
			a = sumGreen[ul.first - 1][ul.second - 1];
			A = sumGreen[ul.first - 1][ul.second];
			B = sumGreen[ul.first][ul.second - 1];
			sumAtIndex = A + B - a + privatePNG.getPixel(ul.first, ul.second)->g;
		}
		else
		{
			a = sumBlue[ul.first - 1][ul.second - 1];
			A = sumBlue[ul.first - 1][ul.second];
			B = sumBlue[ul.first][ul.second - 1];
			sumAtIndex = A + B - a + privatePNG.getPixel(ul.first, ul.second)->b;
		}
		return sumAtIndex;
	}
}

int64_t Stats::GetSumSq(char channel, pair<int, int> ul, int w, int h)
{
	/* Replace the line below with your implementation */
	int64_t sumSqAtIndex = 0;
	// Handle edge cases when you are top & left of image only
	// IM USING w and h cuz the WARNINGS ARE ANNOYING
	if (ul.first == 0 && ul.second == 0 && w > 0 && h > 0)
	{
		// top left of image so just return value at current point;
		if (channel == 'r')
		{
			sumSqAtIndex = (privatePNG.getPixel(0, ul.second)->r * privatePNG.getPixel(0, ul.second)->r);
		}
		else if (channel == 'g')
		{
			sumSqAtIndex = (privatePNG.getPixel(0, ul.second)->g * privatePNG.getPixel(0, ul.second)->g);
		}
		else
		{
			sumSqAtIndex = (privatePNG.getPixel(0, ul.second)->b * privatePNG.getPixel(0, ul.second)->b);
		}
		return sumSqAtIndex;
	}
	else if (ul.first == 0)
	{
		// at left edge of image, so get column sum of first column
		if (channel == 'r')
		{
			int64_t prevSum = sumsqRed[ul.first][ul.second - 1];
			sumSqAtIndex = prevSum + (privatePNG.getPixel(ul.first, ul.second)->r * privatePNG.getPixel(ul.first, ul.second)->r);
		}
		else if (channel == 'g')
		{
			int64_t prevSum = sumsqGreen[ul.first][ul.second - 1];
			sumSqAtIndex = prevSum + (privatePNG.getPixel(ul.first, ul.second)->g * privatePNG.getPixel(ul.first, ul.second)->g);
		}
		else
		{
			int64_t prevSum = sumsqBlue[ul.first][ul.second - 1];
			sumSqAtIndex = prevSum + (privatePNG.getPixel(ul.first, ul.second)->b * privatePNG.getPixel(ul.first, ul.second)->b);
		}
		return sumSqAtIndex;
	}
	else if (ul.second == 0)
	{
		// at top edge of image, so get row sum of first row
		if (channel == 'r')
		{
			int64_t prevSum = sumsqRed[ul.first - 1][0];
			sumSqAtIndex = prevSum + (privatePNG.getPixel(ul.first, ul.second)->r * privatePNG.getPixel(ul.first, ul.second)->r);
		}
		else if (channel == 'g')
		{
			int64_t prevSum = sumsqGreen[ul.first - 1][0];
			sumSqAtIndex = prevSum + (privatePNG.getPixel(ul.first, ul.second)->g * privatePNG.getPixel(ul.first, ul.second)->g);
		}
		else
		{
			int64_t prevSum = sumsqBlue[ul.first - 1][0];
			sumSqAtIndex = prevSum + (privatePNG.getPixel(ul.first, ul.second)->b * privatePNG.getPixel(ul.first, ul.second)->b);
		}
		return sumSqAtIndex;
	}
	else
	{
		int64_t a = 0;
		int64_t A = 0;
		int64_t B = 0;
		if (channel == 'r')
		{
			a = sumsqRed[ul.first - 1][ul.second - 1];
			A = sumsqRed[ul.first - 1][ul.second];
			B = sumsqRed[ul.first][ul.second - 1];
			sumSqAtIndex = A + B - a + (privatePNG.getPixel(ul.first, ul.second)->r * privatePNG.getPixel(ul.first, ul.second)->r);
		}
		else if (channel == 'g')
		{
			a = sumsqGreen[ul.first - 1][ul.second - 1];
			A = sumsqGreen[ul.first - 1][ul.second];
			B = sumsqGreen[ul.first][ul.second - 1];
			sumSqAtIndex = A + B - a + (privatePNG.getPixel(ul.first, ul.second)->g * privatePNG.getPixel(ul.first, ul.second)->g);
		}
		else
		{
			a = sumsqBlue[ul.first - 1][ul.second - 1];
			A = sumsqBlue[ul.first - 1][ul.second];
			B = sumsqBlue[ul.first][ul.second - 1];
			sumSqAtIndex = A + B - a + (privatePNG.getPixel(ul.first, ul.second)->b * privatePNG.getPixel(ul.first, ul.second)->b);
		}
		return sumSqAtIndex;
	}
}

/**
 * Given a rectangle, compute its sum of squared deviations from mean, over all color channels.
 * See written specification for a description of this function.
 **/
double Stats::GetVar(pair<int, int> ul, int w, int h)
{
	/* Replace the line below with your implementation */

	// BETTER EXPLANATION FROM PL:
	// The variability measurement we use is the sum, over all pixels,
	// of the squared difference between the pixel's colour and the
	// rectangle's average colour. We compute these sums independently
	// for the red, green, and blue color channels, and then add them
	// to get total variability.

	// FOR LOOP

	double area = w * h;
	int x = ul.first;
	int y = ul.second;

	double redSum = sumRed[x + w - 1][y + h - 1];
	double greenSum = sumGreen[x + w - 1][y + h - 1];
	double blueSum = sumBlue[x + w - 1][y + h - 1];
	double redSqSum = sumsqRed[x + w - 1][y + h - 1];
	double greenSqSum = sumsqGreen[x + w - 1][y + h - 1];
	double blueSqSum = sumsqBlue[x + w - 1][y + h - 1];

	// Subtract summmations outside x->w and y->h perimeter
	if (x > 0 && y > 0)
	{
		redSum += sumRed[x - 1][y - 1];
		greenSum += sumGreen[x - 1][y - 1];
		blueSum += sumBlue[x - 1][y - 1];

		redSqSum += sumsqRed[x - 1][y - 1];
		greenSqSum += sumsqGreen[x - 1][y - 1];
		blueSqSum += sumsqBlue[x - 1][y - 1];
	}
	if (x > 0)
	{
		redSum -= sumRed[x - 1][y + h - 1];
		greenSum -= sumGreen[x - 1][y + h - 1];
		blueSum -= sumBlue[x - 1][y + h - 1];

		redSqSum -= sumsqRed[x - 1][y + h - 1];
		greenSqSum -= sumsqGreen[x - 1][y + h - 1];
		blueSqSum -= sumsqBlue[x - 1][y + h - 1];
	}

	if (y > 0)
	{
		redSum -= sumRed[x + w - 1][y - 1];
		greenSum -= sumGreen[x + w - 1][y - 1];
		blueSum -= sumBlue[x + w - 1][y - 1];

		redSqSum -= sumsqRed[x + w - 1][y - 1];
		greenSqSum -= sumsqGreen[x + w - 1][y - 1];
		blueSqSum -= sumsqBlue[x + w - 1][y - 1];
	}
	
	double redVar = redSqSum - (redSum * redSum / area);
	double greenVar = greenSqSum - (greenSum * greenSum / area);
	double blueVar = blueSqSum - (blueSum * blueSum / area);

	return redVar + greenVar + blueVar;
}

RGBAPixel Stats::GetAvg(pair<int, int> ul, int w, int h)
{
	/* Replace the line below with your implementation */
	double area = w * h;
	int x = ul.first;
	int y = ul.second;

	double result_red = sumRed[x + w - 1][y + h - 1];
	double result_green = sumGreen[x + w - 1][y + h - 1];
	double result_blue = sumBlue[x + w - 1][y + h - 1];

	// Subtract summmations outside x->w and y->h perimeter
	if (x > 0 && y > 0)
	{
		result_red += sumRed[x - 1][y - 1];
		result_green += sumGreen[x - 1][y - 1];
		result_blue += sumBlue[x - 1][y - 1];
	}
	if (x > 0)
	{
		result_red -= sumRed[x - 1][y + h - 1];
		result_green -= sumGreen[x - 1][y + h - 1];
		result_blue -= sumBlue[x - 1][y + h - 1];
	}

	if (y > 0)
	{
		result_red -= sumRed[x + w - 1][y - 1];
		result_green -= sumGreen[x + w - 1][y - 1];
		result_blue -= sumBlue[x + w - 1][y - 1];
	}

	result_red /= area;
	result_green /= area;
	result_blue /= area;

	return RGBAPixel(result_red, result_green, result_blue);
}

/****************************************************************
 * IF YOU HAVE DEFINED ANY PRIVATE FUNCTIONS IN stats-private.h, *
 * ADD YOUR IMPLEMENTATIONS BELOW                                *
 ****************************************************************/