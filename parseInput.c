#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <ctype.h>

#include "graphData.h"
#include "parseInput.h"
#include "stringHelpers.h"

#define BUFFSIZE 256

int countNumVertices(inputs* inputStructure)
{
	int numVertices = 0;
	char* vertexLine = inputStructure->nodeString;

	for(char* iter = vertexLine; *iter != '\0'; iter++)
	{
		if(*iter != ',' && *iter != ' ')
		{
			numVertices++;
		}
	}

	vertexEnumeration* vertexEnums = malloc(sizeof(vertexEnumeration) * numVertices); // needs a free later
	numVertices = 0;
	for(char* iter = vertexLine; *iter != '\0'; iter++)
	{
		char currentCharacter = *iter;
		// this is not a great way of enumerating the vertices but it works fairly well
		if(currentCharacter != ',' && currentCharacter != ' ')
		{
			vertexEnums[numVertices].vertexName = currentCharacter;
			vertexEnums[numVertices].value = numVertices;
			++numVertices;
		}
	}

	inputStructure->vertexEnumerations = vertexEnums;

	return(numVertices);
}

STATUS scanFile(char* inputFile, graph* graphToPopulate)
{
    FILE* fp = fopen(inputFile, "r");
    inputs* inputStructure = malloc(sizeof(inputs));
    graph* this = graphToPopulate;
    this->graphInputs = inputStructure;

	if(fp == NULL)
	{
		fprintf(stderr, "Failed to open file \"%s\". Exiting\n", inputFile);
		exit(EXIT_FAILURE);
	}
	
	char* line = NULL;

	size_t lineBuffSize = 0; 
    ssize_t lineSize;

	bool foundNodesToken = false;
	bool graphStructureTokenFound = false;
	bool forcedRepresentationTokenFound = false;
	bool foundNodeFile = false;

	STATUS parseStatus = OK;
	
	while(parseStatus == OK && (lineSize = getline(&line, &lineBuffSize, fp)) !=- 1)
    {
		// first check to see if the line is empty
		if(isBlankLine(line) || isCommentedLine(line))
		{
			continue;
		}
		
		// Then look for any tokens
		if(foundNodesToken == false)
		{
			foundNodesToken = getTokenValue(line, "USING_NODES", &inputStructure->nodeString);
			if(foundNodesToken)
			{
				graphToPopulate->numVertices = countNumVertices(inputStructure);
			}
		}

		// Get directed or undirected graph
		if(graphStructureTokenFound == false)
		{
			graphStructureTokenFound = getTokenValue(line, "GRAPH_TYPE", &inputStructure->graphType);
			if(graphStructureTokenFound)
			{
				parseStatus = graphToPopulate->setGraphType(this, inputStructure->graphType);
			}
		}
		
		// look for optional representation token
		if(forcedRepresentationTokenFound == false)
		{
			forcedRepresentationTokenFound = getTokenValue(line, "FORCE_STRUCTURE", &inputStructure->forceRepresentation);
			if(forcedRepresentationTokenFound)
			{
				parseStatus = graphToPopulate->setGraphRepresentation(this, inputStructure->forceRepresentation);
			}
		}

		// Get node file
		if(foundNodeFile == false)
		{
			foundNodeFile = getTokenValue(line, "NODE_FILE", &inputStructure->nodeFile);
			if(foundNodeFile)
			{
				parseStatus = graphToPopulate->setGraphEdges(this, inputStructure->nodeFile);
			}
		}
    }
	
	if(parseStatus == ERROR)
	{
		fprintf(stderr, "ERROR: Failed to process line: %s", line);
	}

	free(inputStructure);
	free(line);
	return(parseStatus);
}
