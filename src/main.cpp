//std
#include <cstdio>
#include <cstdlib>
#include <stdexcept>

//FEA
#include "FEA/inc/Draw/Engine.hpp"
#include "FEA/inc/Mesh/Nodes/DOF.hpp"
#include "FEA/inc/Analysis/Analysis.hpp"
#include "FEA/inc/Analysis/Solvers/StaticNonlinear.hpp"

//Kirigami
#include "Kirigami/inc/Kirigami.hpp"

int main(void)
{
	try
	{
		//data
		Kirigami kirigami;
		kirigami.units(4);
		kirigami.rings(4);
		kirigami.analysis()->solver_static_nonlinear()->step_max(400);
		//solve
		kirigami.create();
		kirigami.solve_static();
		//draw
		fea::draw::Engine(&kirigami).start();
		fea::draw::Engine::plot("data/plot.gp");
	}
	catch(const std::exception& exception)
	{
		printf("%s\n", exception.what());
	}
	//return
	return EXIT_SUCCESS;
}