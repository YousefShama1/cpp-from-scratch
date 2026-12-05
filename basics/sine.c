/* sin and asin, in C, no series.
   Written in 2023 and lost; this is a reconstruction of the same algorithm,
   tidied up with an AI assistant. */

#include <stdio.h>
#include <math.h>	/* only in main, to check the answer against the library */

#define PI    3.14159265358979
#define N     20
#define SCALE 1048576.0

/* square root, Newton's method, no library */
double my_sqrt(double x)
{
	double g = x;
	int i;

	if (x <= 0)
		return 0;

	for (i = 0; i < 40; i++)
		g = (g + x / g) / 2;

	return g;
}

/* sin(x): shrink the angle until sin(y) is just y, then double it back up */
double my_sin(double x)
{
	double y = x, s;
	int i;

	for (i = 0; i < N; i++)
		y = y / 2;

	s = y;
	for (i = 0; i < N; i++)
		s = 2 * s * my_sqrt(1 - s * s);

	return s;
}

/* asin(v): the same identity, backwards */
double my_asin(double v)
{
	double s = v;
	int i;

	for (i = 0; i < N; i++)
		s = s / my_sqrt(2 * (1 + my_sqrt(1 - s * s)));

	return s * SCALE;
}

int main(void)
{
	double x;

	printf("sin\n");
	for (x = 0; x <= PI; x = x + PI / 4)
		printf("  %10.6f   mine %10.6f   lib %10.6f\n", x, my_sin(x), sin(x));

	printf("\nasin\n");
	for (x = 0; x <= 1; x = x + 0.25)
		printf("  %10.6f   mine %10.6f   lib %10.6f\n", x, my_asin(x), asin(x));

	return 0;
}
