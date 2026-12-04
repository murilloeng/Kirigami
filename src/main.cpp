//std
#include <cstdio>
#include <cstdlib>
#include <stdexcept>

//FEA
#include "FEA/inc/Draw/Engine.hpp"

//Kirigami
#include "Kirigami/inc/Kirigami.hpp"

int main(void)
{
	try
	{
		//data
		Kirigami kirigami;
		//solve
		kirigami.setup();
		//draw
		fea::draw::Engine(&kirigami).start();
	}
	catch(const std::exception& exception)
	{
		printf("%s\n", exception.what());
	}
	//return
	return EXIT_SUCCESS;
}