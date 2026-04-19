/*
Name : T. Mahesh
Date : 25-03-2026
Admission ID : 25031_201
Description : Inverted Search 
This project implements an Inverted Search (Inverted Index) database to efficiently search for words across multiple text files. 
It involves creating a database of words and their frequencies, displaying, saving, updating, and querying the index.
*/
#include "inverted.h"

int main(int argc, char *argv[])
{
    F_node *head = NULL;
    M_node *HT[27];
	for(int i=0;i<27;i++)
	{
		HT[i] = NULL;
	}
	if(argc < 2)
	{
		printf("ERROR : No files present in the command line\n");
		exit(0);
	}

    // Validate_files
	validate_files(argv, &head);

    int option;
    do
    {
	printf("Select your choice among following operations:\n1. Create Database\n2. Display Database\n3. Save Database\n4. Search\n5. Update Database\n6. Exit\n\nEnter your choice : ");

	scanf("%d", &option);

	switch (option)
	{
	    case 1:
		create_database(HT, head);
		break;

	    case 2:
		display_database(HT);
		break;

	    case 3:
		save_database(HT);
		    break;

	    case 4:
		search_database(HT);
		break;

	    case 5:
		update_database(HT, &head);
		break;

	    case 6:
		break;

	    default:
		printf("INFO : Please enter the valid option\n");
	}
    }while( option != 6 );

    return 0;
}
