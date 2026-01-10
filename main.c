#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "types.h"
#include "parseInput.h"
#include "graphData.h"

int main(int argc, char** argv)
{
	char* graphFileName = argv[1];

	graph* p_graph = initializeGraph();
	STATUS ret = scanFile(graphFileName, p_graph);

	free(p_graph);
	return((int)ret);
}
