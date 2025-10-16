#include "atomjs.h"

#include <stdio.h>

Val Object_prototype;

FN(Object_className){
	return Str_new("Object");
	}

FN(Object_ValSize){
	return Nb_new(sizeof(Val));
	}

FN(Object_toString){
	char buf[64];
	sprintf(buf,"[%s %p]",Val_getClassName(_this),_this);
	return Str_new(AtomJS_dupStr(buf));
	}

void Object_init(){
	AtomJS_initPrototype(&Object_prototype,NULL,Object_className);
	Val_setMethod((Val*)&Object_prototype,"ValSize",Object_ValSize);
	Val_setMethod((Val*)&Object_prototype,"toString",Object_toString);
	}
