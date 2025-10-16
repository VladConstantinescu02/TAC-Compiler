#include "atomjs.h"

#include <stdio.h>
#include <math.h>

ValNb Nb_prototype;

FN(Nb_className){
	return Str_new("Number");
	}

FN(Nb_ValSize){
	return Nb_new(sizeof(ValNb));
	}

FN(Nb_toString){
	char buf[64];
	sprintf(buf,"%g",((ValNb *)_this)->value);
	return Str_new(AtomJS_dupStr(buf));
	}

FN(Nb_opLess){
	if(nArgs!=1)return AtomJS_exception("invalid number of arguments for Number.opLess. It needs 1 but it received %d.",nArgs);
	double v1=((ValNb *)_this)->value,v2;
	Val *arg=args[0];
	if(arg->prototype==(Val*)&Nb_prototype){
		v2=((ValNb *)arg)->value;
		}else{
		return AtomJS_exception("Number.opLess argument is not a Number");
		}
	return Nb_new(v1<v2);
	}

FN(Nb_opAdd){
	if(nArgs!=1)return AtomJS_exception("invalid number of arguments for Number.opAdd. It needs 1 but it received %d.",nArgs);
	double v1=((ValNb *)_this)->value,v2;
	Val *arg=args[0];
	if(arg->prototype==(Val*)&Nb_prototype){
		v2=((ValNb *)arg)->value;
		}else{
		return AtomJS_exception("Number.opAdd argument is not a Number");
		}
	return Nb_new(v1+v2);
	}

FN(Nb_opSub){
	if(nArgs!=1)return AtomJS_exception("invalid number of arguments for Number.opSub. It needs 1 but it received %d.",nArgs);
	double v1=((ValNb *)_this)->value,v2;
	Val *arg=args[0];
	if(arg->prototype==(Val*)&Nb_prototype){
		v2=((ValNb *)arg)->value;
		}else{
		return AtomJS_exception("Number.opSub argument is not a Number");
		}
	return Nb_new(v1-v2);
	}

FN(Nb_opMul){
	if(nArgs!=1)return AtomJS_exception("invalid number of arguments for Number.opMul. It needs 1 but it received %d.",nArgs);
	double v1=((ValNb *)_this)->value,v2;
	Val *arg=args[0];
	if(arg->prototype==(Val*)&Nb_prototype){
		v2=((ValNb *)arg)->value;
		}else{
		return AtomJS_exception("Number.opMul argument is not a Number");
		}
	return Nb_new(v1*v2);
	}

FN(Nb_sqrt){
	if(nArgs)return AtomJS_exception("invalid number of arguments for Number.sqrt. It needs 0 but it received %d.",nArgs);
	return Nb_new(sqrt(((ValNb *)_this)->value));
	}

void Nb_init(){
	AtomJS_initPrototype((Val*)&Nb_prototype,&Object_prototype,Nb_className);
	Val_setMethod((Val*)&Nb_prototype,"ValSize",Nb_ValSize);
	Val_setMethod((Val*)&Nb_prototype,"toString",Nb_toString);
	Val_setMethod((Val*)&Nb_prototype,"opLess",Nb_opLess);
	Val_setMethod((Val*)&Nb_prototype,"opAdd",Nb_opAdd);
	Val_setMethod((Val*)&Nb_prototype,"opSub",Nb_opSub);
	Val_setMethod((Val*)&Nb_prototype,"opMul",Nb_opMul);
	Val_setMethod((Val*)&Nb_prototype,"sqrt",Nb_sqrt);
	Nb_prototype.value=0;
	}

Val *Nb_new(double value){
	ValNb *nb=(ValNb *)Val_newWithSize((Val*)&Nb_prototype,sizeof(ValNb));
	nb->value=value;
	return (Val*)nb;
	}
