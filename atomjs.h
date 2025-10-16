#pragma once

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct Val Val;

// on success returns a Val*. On error returns NULL and sets the global variable exceptionObj with the exception object
typedef Val *(*Fn)(Val *_this,int nArgs,Val **args);
#define FN(name) Val *name(Val *_this,int nArgs,Val **args)

extern Val *exceptionObj;	// set to an exception object on error

typedef struct Member{
	const char *name;
	Fn method;
	Val *value;		// used if method==NULL
	} Member;

#define VAL_COMMON		\
	Val *prototype;		\
	size_t nMembers;		\
	Member *members;

struct Val{
	VAL_COMMON
	};

Val *Val_newWithSize(Val *prototype,size_t nBytes);
Val *Val_new(Val *prototype);
Member *Val_addMember(Val *obj,const char *name);
Member *Val_findLocalMember(Val *obj,const char *name);
Member *Val_findMember(Val *obj,const char *name);
Member *Val_requireMember(Val *obj,const char *name);
Val *Val_ensurePrototype(Val *obj,Val *prototype);
Val *Val_setMethod(Val *obj,const char *name,Fn method);
Val *Val_setAttribute(Val *obj,const char *name,Val *value);
Val *Val_callMember(Val *_this,const char *name,int nArgs,Val **args);
Val *Val_call(Val *_this,const char *name,int nArgs,Val **args);
Val *Val_set(Val *_this,const char *name,Val *value);
Val *Val_getMember(Val *obj,const char *name);
Val *Val_setMember(Val *obj,const char *name,Val *value);
const char *Val_getClassName(Val *obj);
void Val_dump(Val *obj);
int Val_isTrue(Val *obj);		// returns 1 if the object is considered true, 0 if it is considered false

extern Val Object_prototype;

extern Val Undefined_prototype;
void Undefined_init();						// initializes the Undefined_prototype object

typedef struct ValNb{
	VAL_COMMON
	double value;
	} ValNb;

extern ValNb Nb_prototype;				// prototype object for numbers
void Nb_init();										// initializes the Str_prototype object
Val *Nb_new(double value);

typedef struct ValArray{
	VAL_COMMON
	Val **values;
	size_t len,size;
	} ValArray;

extern ValArray Array_prototype;				// prototype object for arrays
void Array_init();											// initializes the Array_prototype object
Val *Array_new();

typedef struct ValStr{
	VAL_COMMON
	const char *value;
	} ValStr;

extern ValStr Str_prototype;				// prototype object for strings
void Str_init();									// initializes the Str_prototype object
Val *Str_new(const char *str);		// the string is not copied, so it must remain valid

void *AtomJS_memAlloc(size_t size);
void *AtomJS_memAllocAtomic(size_t size);		// allocates memory that does not contain pointers
void *AtomJS_memRealloc(void *ptr,size_t size);
char *AtomJS_dupStr(const char *str);
Val *AtomJS_exception(const char *msg,...);	// sets exceptionObj to a new exception object with the given message; returns NULL
void AtomJS_checkException();					// if exceptionObj is set, prints the exception message and exits
void AtomJS_initPrototype(Val *prototype,Val *parent,Fn className);

extern Val Global_prototype;

// returns the global object which contains all global variables and functions
// on error returns NULL
Val *AtomJS_init();

#ifdef __cplusplus
	}
#endif
