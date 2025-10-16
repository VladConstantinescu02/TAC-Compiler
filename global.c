#include "atomjs.h"

#include <stdio.h>
#include <string.h>

Val Global_prototype;

FN(Global_className){
	return Str_new("Global");
	}

FN(Global_writeln){
	for(;nArgs--;args++){
		Val *arg=*args;
		Val *s=Val_callMember(arg,"toString",0,NULL);
		if(!s)return NULL;
		if(s->prototype==(Val*)&Str_prototype){
			const char *str0=((ValStr*)s)->value;
			fwrite(str0,1,strlen(str0),stdout);
			}else{
			return AtomJS_exception("%s.toString() does not return a String",Val_getClassName(s));
			}
		}
	fwrite("\n",1,1,stdout);
	return _this;
	}

void Global_init(){
	AtomJS_initPrototype(&Global_prototype,&Object_prototype,Global_className);
	Val_setMethod(&Global_prototype,"writeln",Global_writeln);
	}

