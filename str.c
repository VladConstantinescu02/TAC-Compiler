#include "atomjs.h"

#include <string.h>

ValStr Str_prototype;

FN(Str_className){
	return Str_new("String");
	}

FN(Str_ValSize){
	return Nb_new(sizeof(ValStr));
	}

FN(Str_toString){
	return _this;
	}

FN(Str_opAdd){
	if(nArgs!=1)return AtomJS_exception("invalid number of arguments for String.opAdd. It needs 1 but it received %d.",nArgs);
	Val *s=Val_callMember(args[0],"toString",0,NULL);
	if(s->prototype!=(Val *)&Str_prototype)return AtomJS_exception("String.opAdd argument cannot be converted to String using its toString method");
	const char *str0=((ValStr *)_this)->value;
	const char *str1=((ValStr *)s)->value;
	size_t n0=strlen(str0),n1=strlen(str1)+1;
	char *str=(char *)AtomJS_memAllocAtomic(n0+n1);
	memcpy(str,str0,n0);
	memcpy(str+n0,str1,n1);
	return Str_new(str);
	}

void Str_init(){
	AtomJS_initPrototype((Val*)&Str_prototype,&Object_prototype,Str_className);
	Val_setMethod((Val*)&Str_prototype,"ValSize",Str_ValSize);
	Val_setMethod((Val*)&Str_prototype,"toString",Str_toString);
	Val_setMethod((Val*)&Str_prototype,"opAdd",Str_opAdd);
	Str_prototype.value="";
	}

Val *Str_new(const char *str){
	ValStr *s=(ValStr *)Val_newWithSize((Val*)&Str_prototype,sizeof(ValStr));
	s->value=str;
	return (Val*)s;
	}
