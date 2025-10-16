#include "atomjs.h"
#include "gc.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <stdarg.h>

Val *exceptionObj;

//------- Val -------
Val *Val_newWithSize(Val *prototype,size_t nBytes){
	Val *v=(Val *)AtomJS_memAlloc(nBytes);
	v->prototype=prototype;
	if(prototype){
		// copy vars from prototype
		Member *m=prototype->members;
		for(size_t n=prototype->nMembers;n;n--,m++){
			if(!m->method){
				Member *mNew=Val_addMember(v,m->name);
				mNew->method=NULL;
				mNew->value=m->value;
				}
			}
		}else{
		v->nMembers=0;
		v->members=NULL;
		}
	return v;
	}

Val *Val_new(Val *prototype){
	size_t nBytes;
	if(prototype){
		Val *vs=Val_callMember(prototype,"ValSize",0,NULL);
		nBytes=(size_t)((ValNb *)vs)->value;
		}else{
		nBytes=sizeof(Val);
		}
	return Val_newWithSize(prototype,nBytes);
	}

Member *Val_addMember(Val *obj,const char *name){
	size_t nMembers=obj->nMembers;
	Member *members=obj->members;
	members=(Member *)AtomJS_memRealloc(members,(nMembers+1)*sizeof(Member));
	Member *m=&members[nMembers];
	m->name=AtomJS_dupStr(name);
	obj->nMembers=nMembers+1;
	obj->members=members;
	return m;
	}

Member *Val_findLocalMember(Val *obj,const char *name){
	Member *m=obj->members;
	for(size_t n=obj->nMembers;n;n--,m++){
		if(strcmp(name,m->name)==0){
			return m;
			}
		}
	return NULL;
	}

Member *Val_findMember(Val *obj,const char *name){
	Member *m=Val_findLocalMember(obj,name);
	if(m)return m;
	Val *p=obj->prototype;
	if(p)return Val_findMember(p,name);
	return NULL;
	}

Member *Val_requireMember(Val *obj,const char *name){
	Member *m=Val_findMember(obj,name);
	if(m)return m;
	AtomJS_exception("%s has no member named '%s'",Val_getClassName(obj),name);
	return NULL;
	}

Val *Val_ensurePrototype(Val *obj,Val *prototype){
	if(!obj)return NULL;
	if(obj->prototype!=prototype)return AtomJS_exception("%s is not a %s",Val_getClassName(obj),Val_getClassName(prototype));
	return obj;
	}

Val *Val_setMethod(Val *obj,const char *name,Fn method){
	Member *m=Val_findLocalMember(obj,name);
	if(!m)m=Val_addMember(obj,name);
	m->method=method;
	return obj;
	}

Val *Val_setAttribute(Val *obj,const char *name,Val *value){
	Member *m=Val_findLocalMember(obj,name);
	if(!m)m=Val_addMember(obj,name);
	m->method=NULL;
	m->value=value;
	return obj;
	}

const char *Val_getClassName(Val *obj){
	Val *className=Val_callMember(obj,"className",0,NULL);
	return ((ValStr *)className)->value;
	}

void Val_dump(Val *obj){
	if(!obj){
		puts("NULL");
		return;
		}
	printf("%s@%p{",Val_getClassName(obj),obj);
	Member *m=obj->members;
	for(size_t n=obj->nMembers;n;n--,m++){
		printf("%s",m->name);
		if(m->method){
			printf("()");
			}else{
			printf(":%s",Val_getClassName(m->value));
			}
		if(n>1)printf(", ");
		}
	puts("}");
	}

int Val_isTrue(Val *obj){
	Val *prototype=obj->prototype;
	if(prototype==(Val*)&Nb_prototype)return ((ValNb*)obj)->value!=0;
	if(prototype==(Val *)&Str_prototype)return ((ValStr *)obj)->value[0]!=0;
	return 1;
	}

Val *Val_callMember(Val *_this,const char *name,int nArgs,Val **args){
	Member *m=Val_requireMember(_this,name);
	if(!m)return NULL;
	Fn method=m->method;
	if(method){
		return method(_this,nArgs,args);
		}else{
		assert(0);
		}
	}

Val *Val_call(Val *_this,const char *name,int nArgs,Val **args){
	// first try to call a member of _this
	Member *m=Val_findMember(_this,name);
	if(m && m->method){
		return m->method(_this,nArgs,args);
		}
	// then try to call member of Global_prototype
	m=Val_requireMember(&Global_prototype,name);
	if(m && m->method){
		return m->method(_this,nArgs,args);
		}
	AtomJS_exception("cannot find a function named '%s'",name);
	return NULL;
	}

Val *Val_set(Val *_this,const char *name,Val *value){
	// first try to set a member of _this
	Member *m=Val_findMember(_this,name);
	if(m){
		if(m->method)return AtomJS_exception("AtomJS cannot set methods");
		return m->value=value;
		}
	// then try to set a member of Global_prototype
	m=Val_requireMember(&Global_prototype,name);
	if(m){
		if(m->method)return AtomJS_exception("AtomJS cannot set methods");
		return m->value=value;
		}
	AtomJS_exception("cannot find a variable named '%s'",name);
	return NULL;
	}

Val *Val_getMember(Val *obj,const char *name){
	Member *m=Val_findLocalMember(obj,name);
	if(m){
		if(m->method){
			return AtomJS_exception("AtomJS cannot make values from methods");
			}else{
			return m->value;
			}
		}else{
		m=Val_findMember(&Global_prototype,name);
		if(m){
			if(m->method){
				return AtomJS_exception("AtomJS cannot make values from methods");
				}else{
				return m->value;
				}
			}else{
			return AtomJS_exception("cannot find a variable named '%s'",name);
			}
		}
	}

Val *Val_setMember(Val *obj,const char *name,Val *value){
	Member *m=Val_findLocalMember(obj,name);
	if(m){
		if(m->method){
			return AtomJS_exception("AtomJS cannot set methods");
			}else{
			m->value=value;
			}
		}else{
		m=Val_findMember(&Global_prototype,name);
		if(m){
			if(m->method){
				return AtomJS_exception("AtomJS cannot set methods");
				}else{
				m->value=value;
				}
			}else{
			return AtomJS_exception("cannot find a variable named '%s'",name);
			}
		}
	return value;
	}

//------- AtomJS -------
void *AtomJS_memAlloc(size_t size){
	void *p=GC_MALLOC(size);
	if(!p){
		fputs("\nAtomJS error: not enough memory\n",stderr);
		exit(EXIT_FAILURE);
		}
	return p;
	}

void *AtomJS_memAllocAtomic(size_t size){
	void *p=GC_MALLOC_ATOMIC(size);
	if(!p){
		fputs("\nAtomJS error: not enough memory\n",stderr);
		exit(EXIT_FAILURE);
		}
	return p;
	}

void *AtomJS_memRealloc(void *ptr,size_t size){
	void *p=GC_REALLOC(ptr,size);
	if(!p){
		fputs("\nAtomJS error: not enough memory\n",stderr);
		exit(EXIT_FAILURE);
		}
	return p;
	}

char *AtomJS_dupStr(const char *str){
	size_t n=strlen(str)+1;
	char *s=(char *)AtomJS_memAllocAtomic(n);
	return memcpy(s,str,n);
	}

Val *AtomJS_exception(const char *msg,...){
	va_list ap;
	va_start(ap,msg);
	size_t n=vsnprintf(NULL,0,msg,ap);
	va_end(ap);
	char *s=(char *)AtomJS_memAllocAtomic(n+1);
	va_start(ap,msg);
	vsnprintf(s,n+1,msg,ap);
	va_end(ap);
	exceptionObj=Str_new(s);
	return NULL;
	}

void AtomJS_checkException(){
	if(exceptionObj){
		Val *str=Val_ensurePrototype(Val_callMember(exceptionObj,"toString",0,NULL),(Val*)&Str_prototype);
		if(str){
			fprintf(stderr,"AtomJS exception: %s\n",((ValStr *)str)->value);
			}else{
			fprintf(stderr,"AtomJS invalid exception: cannot cast %s to String\n",Val_getClassName(exceptionObj));
			}
		exit(EXIT_FAILURE);
		}
	}

void AtomJS_initPrototype(Val *prototype,Val *parent,Fn className){
	prototype->prototype=parent;
	Val_setMethod(prototype,"className",className);
	}

void Student_init();

Val *AtomJS_init(){
	GC_INIT();

	// init predefined prototypes
	Str_init();
	Object_init();
	Undefined_init();
	Nb_init();
	Array_init();
	Global_init();

	Student_init();

	return &Global_prototype;
	}

