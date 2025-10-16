#include "atomjs.h"

Val Undefined_prototype;

FN(Undefined_className){
	return Str_new("Undefined");
	}

void Undefined_init(){
	AtomJS_initPrototype(&Undefined_prototype,&Object_prototype,Undefined_className);
	}
