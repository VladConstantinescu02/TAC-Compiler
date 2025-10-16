#include "atomjs.h"

#include <stdio.h>
#include <string.h>

FN(Nb_opDiv){
	if(nArgs!=1)return AtomJS_exception("invalid number of arguments for Number.opAdd. It needs 1 but it received %d.",nArgs);
	double v1=((ValNb *)_this)->value,v2;
	Val *arg=args[0];
	if(arg->prototype==(Val*)&Nb_prototype){
		v2=((ValNb *)arg)->value;
		}else{
		return AtomJS_exception("Number.opAdd argument is not a Number");
		}
	return Nb_new(v1*v2);
	}

void Student_init(){

	/* 
	Here to add and define other operations 
	Implement DIV - done

	Modify only here

	Main purpose of lab - complete functions for a runtime  
	file we wili receive

	2 Functions: 	* loadFile() - method of class String, loads contents of a file
					* saveFile() - saves the text from an argc in a file

	Ex:

	writeln("1.txt".loadFile());
	"2.txt".saveFile("Frunza verde");
	*/

	Val_setMethod((Val*)&Nb_prototype,"opDiv",Nb_opDiv);

	}

