#include "atomjs.h"

#include <stdio.h>
#include <math.h>
#include <string.h>

ValArray Array_prototype;

FN(Array_className){
	return Str_new("Array");
	}

FN(Array_ValSize){
	return Nb_new(sizeof(ValArray));
	}

FN(Array_toString){
	Val **iter=((ValArray *)_this)->values;
	size_t len=((ValArray *)_this)->len;
	char *ret=NULL;
	size_t retLen=0;
	for(;len;len--,iter++){
		Val *s=Val_callMember(*iter,"toString",0,NULL);
		if(s->prototype!=(Val *)&Str_prototype)return AtomJS_exception("Array.toString element cannot be converted to String using its toString method");
		const char *str=((ValStr *)s)->value;
		size_t n=strlen(str)+1;
		char *newRet=(char *)AtomJS_memRealloc(ret,retLen+1+n);
		if(retLen){
			newRet[retLen]=',';
			memcpy(newRet+retLen+1,str,n);
			retLen+=n;
			} else{
			memcpy(newRet,str,n);
			retLen+=n-1;
			}
		ret=newRet;
		}
	return Str_new(ret?ret:"");
	}

FN(Array_push){
	if(nArgs!=1)return AtomJS_exception("invalid number of arguments for Array.push. It needs 1 but it received %d.",nArgs);
	ValArray *a=(ValArray *)_this;
	if(a->len==a->size){
		size_t newSize=a->size*2+8;
		Val **newValues=(Val **)AtomJS_memRealloc(a->values,newSize*sizeof(Val *));
		a->values=newValues;
		a->size=newSize;
		}
	a->values[a->len]=args[0];
	a->len++;
	return Nb_new(a->len);
	}

void Array_init(){
	AtomJS_initPrototype((Val*)&Array_prototype,&Object_prototype,Array_className);
	Val_setMethod((Val*)&Array_prototype,"ValSize",Array_ValSize);
	Val_setMethod((Val*)&Array_prototype,"toString",Array_toString);
	Val_setMethod((Val*)&Array_prototype,"push",Array_push);
	}

Val *Array_new(double value){
	ValArray *a=(ValArray *)Val_newWithSize((Val*)&Array_prototype,sizeof(ValArray));
	return (Val*)a;
	}
