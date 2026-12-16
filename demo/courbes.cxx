
#include <sciplot/sciplot.hpp>
#include <cmath>

using namespace sciplot;

int main()
{
    const double epsilon = 1.0;
    const double sigma = 1.0;
    const int N = 1000;

    // Préallocation des vecteurs
    Vec r(N);
    Vec U(N);

    for (int i = 0; i < N; ++i)
    {
        double rij = 0.85 + (3.0 - 0.85) * i / (N - 1);

        double sr6 = std::pow(sigma / rij, 6);
        double potentiel = 4.0 * epsilon * sr6 * (sr6 - 1.0);

        r[i] = rij;
        U[i] = potentiel;
    }

    Plot2D plot;

    plot.xlabel("Distance r");
    plot.ylabel("Potentiel U(r)");
    plot.xrange(0.85, 3.0);
    plot.yrange(-1.2, 3.0);
    plot.grid().show();

    plot.drawCurve(r, U)
        .label("Lennard-Jones")
        .lineWidth(2);

    plot.legend();

    Figure fig = {{plot}};
    Canvas canvas = {{fig}};
    canvas.size(1000, 600);

    canvas.show();
    canvas.save("lennard_jones.pdf");

    return 0;
}
