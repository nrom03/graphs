#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

// detect blank lines
bool isBlankLine(char* line)
{
	_Bool isBlank = true;

	for (int ii = 0; line[ii] != '\0'; ii++)
	{
		if(line[ii] != ' ')
		{
			isBlank = false;
			break;
		}
	}

	return(isBlank);
}

// detect comments
bool isCommentedLine(char* line)
{
	char* pos = strchr(line, '/');
	bool potentialComment = pos == NULL ? false :
			  	  	  	    (*(pos + 1) != ' ' ? false : true); // do not want to flag file paths as potential comments
	bool hasComment = potentialComment && (*(pos + 1) == '/') ? true : false;
	bool allLeadingWhiteSpace = true;
	int charactersTraversed = 0;

	// if there is a valid comment somewhere
	if(hasComment)
	{
		while(line != pos && allLeadingWhiteSpace)
		{
			if(*line != ' ')
			{
				allLeadingWhiteSpace = false;
			}
			++charactersTraversed;
			++line;
		}

		line -= charactersTraversed; // put the pointer back to how it was

		if(allLeadingWhiteSpace)
		{
			return(true);
		}
		else
		{
			return(false); // too much ambiguity if the leading characters before the comment are valid tokens, let token grabber manage them
		}
	}
	else if(potentialComment)
	{
		// did not have a valid comment and has the makings of a potential comment
		// give a warning about invalid commenting of the line and that it will be ignored
		fprintf(stderr, "WARNING: invalid comment detected as:\n%sAttempting to Process.\n", line);
		return(false);
	}
	return(false);
}

bool getTokenValue(char* line, const char* tokenToFind, char** value)
{
	// first ensure the current line has the token we're looking for, if it doesn't return false and continue
	// assume the line is not commented, and not empty
	size_t sizeOfTarget = strlen(tokenToFind);
	bool foundTarget = false;

	// loop through input line
	char iter = line[0];

	// advance line pointer until it is no longer pointing to whitespace or has reached null character or comment identifier
	int stepsForward = 0;
	while(line[0] == ' ' || line[0] == '\n' || (line[0] == '/' && line[1] == '/'))
	{
		++stepsForward;
		++line;
	}

	// check it
	foundTarget = !strncmp(line, tokenToFind, sizeOfTarget);

	line -= stepsForward; // reset pointer

	if(!foundTarget)
	{
		return(false);
	}
	else
	{
		// begin reading from the ":" symbol onwards
		char* token = strchr(line, ':');

		// if it was null, the line was not formatted properly, not every token might cause a crash though
		// just return a false and handle everything else later when essential tokens are missing
		if(token == NULL)
		{
			fprintf(stderr, "Error parsing input file for token \"%s\"/ No \":\" character found.\n", tokenToFind);
			return(false);
		}
		else
		{
			// advance token to point past :
			iter = *(++token);

			int startCopyIdx = sizeOfTarget + stepsForward + 1; // start copying from last character of target onward
			int stopCopyIdx = startCopyIdx; // this will be last character (null / newline inclusive)
			int numCharactersToCopy = 0;

			while(iter != '\n' && iter != '\0' && iter != '/')
			{
				// if the iter is a space and no "real" characters have been counted yet, want to just continue.
				// if a non-space character is read, want to update the numCharacterToCopy until done.
				if(iter != ' ' || numCharactersToCopy != 0)
				{
					++numCharactersToCopy;
				}
				else
				{
					++startCopyIdx;
				}
				++stopCopyIdx;
				iter = *(++token);
			}

			// allocate a chunk of memory to copy the characters into
			char* tempValue = malloc(sizeof(char) * numCharactersToCopy);

			// advance line pointer to the start copy Idx;
			line += startCopyIdx;
			line[stopCopyIdx] = '\0'; // null terminate line pointer before the copy

			// copy the contents of the line pointer into the new area for it
			strncpy(tempValue, line, numCharactersToCopy);
			*value = tempValue;
			return(true);
		}
	}
}

int getIntegerFromString(char* startingPosition)
{
	printf("DEBUG: RETURNING NUMBER 2\n");
	return(2);
}
