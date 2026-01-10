#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "graphData.h"
#include "parseInput.h"
#include "stringHelpers.h"

STATUS setGraphType(graph* this, char* token)
{
	const char* directedToken = "DIRECTED";
	const char* unDirectedToken = "UNDIRECTED";

	if(strncmp(token, directedToken, strlen(directedToken)))
	{
		this->type = DIRECTED;
		return(OK);
	}
	else if(strncmp(token, unDirectedToken, strlen(unDirectedToken)))
	{
		this->type = UNDIRECTED;
		return(OK);
	}
	else
	{
		fprintf(stderr, "ERROR: No support for token: %s", token);
		fprintf(stderr, "Choose from either \"DIRECTED\" or \"UNDIRECTED\"\n");
		return(ERROR);
	}
}

STATUS setGraphRepresentation(graph* this, char* token)
{
	const char* adjacencyMatrixToken = "ADJACENCY_MATRIX";
	const char* adjacencyListToken = "ADJACENCY_LIST";

	if(strncmp(token, adjacencyMatrixToken, strlen(adjacencyMatrixToken)))
	{
		this->representationType = MATRIX;
		this->graphRepresentation->adjacencyList = NULL;
		return(OK);
	}
	else if(strncmp(token, adjacencyListToken, strlen(adjacencyListToken)))
	{
		this->representationType = LIST;
		this->graphRepresentation->adjacencyMatrix = NULL;
		return(OK);
	}
	else
	{
		this->representationType = AUTO;
		printf("Notice: Automatically determining optimal memory representation of graph structure.\n");
		return(OK);
	}
}

STATUS processNodeLine(char* nodeLine, graph* g, bool usingWeights, vertexEnumeration* enumerationTable)
{
	unsigned char nodeFrom = '\0';
	unsigned char nodeTo = '\0';
	unsigned char currentCharacter;
	int weight = 0;
	int charactersTraversed = 0;
	bool weightSet = false;

	for(char* iter = nodeLine; *iter != '\0' && *iter != '/'; iter++)
	{
		currentCharacter = *iter;
		charactersTraversed++;
		if(currentCharacter != ',' && currentCharacter != ' ')
		{
			if(nodeFrom == '\0')
			{
				nodeFrom = currentCharacter;
			}
			else if(nodeTo == '\0')
			{
				nodeTo = currentCharacter;
			}
			else if(weight == 0)
			{
				if(usingWeights == false)
				{
					printf("ERROR: line: %s contains a weight whereas other edges may not. Exiting.\n", nodeLine);
					return(ERROR);
				}

				// iterator is sitting at the first numeric character, need to count the number of numbers...
				char* numStart = nodeLine + charactersTraversed;
				weight = getIntegerFromString(numStart);
				weightSet = true;
			}
		}
	}

	if(usingWeights == true && weightSet == false)
	{
		fprintf(stderr, "ERROR: line: %s does not contain a weight whereas other lines may. Exiting.\n", nodeLine);
		return(ERROR);
	}

	// No errors, update representation accordingly
	switch(g->representationType)
	{
		case MATRIX:
		{
			// TODO: best course of action here is to take every weight assigned in the matrix and add 1 to it to differentiate from 0 as in no edge to 0 as in no cost. Increasing by 1 levels everything out enough
			if(weight == 0 && usingWeights == true)
			{
				printf("Warning: Weight of 0 assigned to edge connected node %c to node %c.\n", nodeFrom, nodeTo);
				printf("Functionality supported for adjacency matrix, but adjacency list may be optimal for this.\n");
			}
			g->graphRepresentation->adjacencyMatrix[enumerationTable[nodeFrom].value][enumerationTable[nodeTo].value] = weight;
			break;
		}
		case LIST:
		{
			break;
		}
		default:
		{
			// handling this case is overkill since it should already be resolved, this is protecting myself from doing something goofy with it in the future though
			fprintf(stderr, "ERROR: Graph edge representation not set. Exiting.\n");
			return(ERROR);
		}
	}
	return(OK);
}

bool determineDoctrine(char* nodeLine)
{
	bool nodeAfound = false;
	bool nodeBfound = false;
	bool weightFound = false;

	for(char* iter = nodeLine; (*iter != '\0' && *iter != '/') && !(nodeAfound && nodeBfound && weightFound); iter++)
	{
		if(*iter != ',' && *iter != ' ')
		{
			if(nodeAfound == false)
			{
				nodeAfound = true;
			}
			else if(nodeBfound == false)
			{
				nodeBfound = true;
			}
			else if(weightFound == false)
			{
				weightFound = true;
			}
		}
	}
	return(nodeAfound && nodeBfound && weightFound);
}

// Function not done - each vertex will contain a linked list of adjacent nodes
STATUS setupAdjacencyList(graph* g, char* nodeFile, vertexEnumeration* enumerationTable)
{
	printf("ERROR: I haven't made this work yet...\n");
	return(ERROR);
}

STATUS setupAdjacencyMatrix(graph* g, char* nodeFile, vertexEnumeration* enumerationTable)
{
	// Setup
	g->graphRepresentation->adjacencyList = NULL;
	g->graphRepresentation->adjacencyMatrix = malloc(sizeof(int* ) * g->numVertices); // integer value stored in matrix location will be the weight of the edge
	if(g->graphRepresentation->adjacencyMatrix == NULL)
	{
		fprintf(stderr, "ERROR: Failed to allocate memory for adjacency Matrix: column\n");
		return(ERROR);
	}

	for(int ii = 0; ii < g->numVertices; ii++)
	{
		g->graphRepresentation->adjacencyMatrix[ii] = malloc(sizeof(int) * g->numVertices);
		if(g->graphRepresentation->adjacencyMatrix[ii] == NULL)
		{
			fprintf(stderr, "ERROR: Failed to allocate memory for adjacency Matrix: row %d\n", ii);
			return(ERROR);
		}
	}

	// Now need to process the edges the input file calls out
	char* line = NULL;
	FILE* fp = fopen(nodeFile, "r");
	if(fp == NULL)
	{
		fprintf(stderr, "ERROR: failed to open node file: %s.\n", nodeFile);
		return(ERROR);
	}

	size_t lineBuffSize = 0;
	ssize_t lineSize;
	bool usingWeights = false; // using weights will be determined from first line - if no weight there but weight found in later line, return bad parse and print an error

	STATUS parseStatus = OK;

	// first pass just to compute the number of edges
	int numEdges = 0;
	while((lineSize = getline(&line, &lineBuffSize, fp)) !=- 1)
	{
		if(!isCommentedLine(line) && !isBlankLine(line))
		{
			++numEdges;
		}
	}

	g->numEdges = numEdges;

	// second pass to process
	int edgesProcessed = 0;
	fseek(fp, 0, SEEK_SET);

	while(parseStatus == OK && (lineSize = getline(&line, &lineBuffSize, fp)) != -1)
	{
		if(isCommentedLine(line) || isBlankLine(line))
		{
			continue;
		}

		if(edgesProcessed == 0)
		{
			usingWeights = determineDoctrine(line);
		}

		parseStatus = processNodeLine(line, g, usingWeights, enumerationTable);

		// all okay - continue
	}

	// All okay, return successful setup
	free(line);
	return(OK);
}

// Function not done, but template is somewhat correct
void determineDynamicGraphRepresentation(graph* g, char* nodeFile)
{
	// DEFAULT DEFAULT DEFAULT - for debugging and initial implementation purposes only
	g->representationType = MATRIX;
}

// I forget why I did this
void populateEnumerationTable(vertexEnumeration* enumerationTable, graph* g)
{
	vertexEnumeration* knownVertexEnumerations = g->graphInputs->vertexEnumerations;
	for(int ii = 0; ii < g->numVertices; ii++)
	{
		vertexEnumeration currentEnumeration = knownVertexEnumerations[ii];
		enumerationTable[(unsigned char)currentEnumeration.vertexName].vertexName = currentEnumeration.vertexName;
		enumerationTable[(unsigned char)currentEnumeration.vertexName].value = currentEnumeration.value;
	}
}

STATUS setGraphEdges(graph* this, char* nodeFile)
{
	STATUS output;
	int numRetries = 0; // This will be used when the represenation of the graph has not been defined and needs to be determined from the sparsity.

	// allocate a table the size of the maximum number of ascii characters for fast lookups
	vertexEnumeration* enumerationTable = malloc(sizeof(enumerationTable) * 256);
	populateEnumerationTable(enumerationTable, this);

	for(int ii = 0; ii <= numRetries; ii++)
	{
		switch(this->representationType)
		{
			case MATRIX:
			{
				output = setupAdjacencyMatrix(this, nodeFile, enumerationTable);
				break;
			}
			case LIST:
			{
				output = setupAdjacencyList(this, nodeFile, enumerationTable);
				break;
			}
			default:
			{
				numRetries = 1;
				determineDynamicGraphRepresentation(this, nodeFile);
				break;
			}
		}
	}

	// representation type has to have been resolved by the time we get here, if it hasn't program needs to exit
	if(this->representationType == AUTO)
	{
		return(ERROR);
	}

	free(enumerationTable);
	return(output);
}

graph* initializeGraph(void)
{
	graph* graphOut = malloc(sizeof(graph));
	graphOut->setGraphRepresentation = setGraphRepresentation;
	graphOut->setGraphType = setGraphType;
	graphOut->graphRepresentation = malloc(sizeof(representation)); // this needs a free later
	return(graphOut);// this needs a free later
}
