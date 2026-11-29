#ifndef clox_object_h
#define clox_object_h

#include "chunk.h"
#include "common.h"
#include "table.h"
#include "value.h"
#include <stdint.h>

#define OBJ_TYPE(value) (AS_OBJ(value)->type)

#define IS_STRING(value) (isObjType(value, OBJ_STRING))

#define AS_STRING(value) ((ObjString *)AS_OBJ(value))
#define AS_CSTRING(value) (((ObjString *)AS_OBJ(value))->chars)

#define IS_FUNCTION(value) (isObjType(value, OBJ_FUNCTION))
#define AS_FUNCTION(value) ((ObjFunction *)AS_OBJ(value))

#define IS_NATIVE(value) (isObjType(value, OBJ_NATIVE))
#define AS_NATIVE(value) (((ObjNative *)AS_OBJ(value))->function)

#define IS_CLOSURE(value) (isObjType(value, OBJ_CLOJURE))
#define AS_CLOSURE(value) (((ObjClosure *)AS_OBJ(value)))

#define IS_CLASS(value) (isObjType(value, OBJ_CLASS))
#define AS_CLASS(value) (((ObjClass *)AS_OBJ(value)))

#define IS_INSTANCE(value) (isObjType(value, OBJ_INSTANCE))
#define AS_INSTANCE(value) (((ObjInstance *)AS_OBJ(value)))

#define IS_BOUND_METHOD(value) (isObjType(value, OBJ_BOUND_METHOD))
#define AS_BOUND_METHOD(value) (((ObjBoundMethod *)AS_OBJ(value)))

#define IS_ARRAY(value) (isObjType(value, OBJ_ARRAY))
#define AS_ARRAY(value) (((ObjArray *)AS_OBJ(value)))

typedef enum {
  OBJ_FUNCTION,
  OBJ_STRING,
  OBJ_NATIVE,
  OBJ_CLOSURE,
  OBJ_UPVALUE,
  OBJ_CLASS,
  OBJ_INSTANCE,
  OBJ_BOUND_METHOD,
  OBJ_ARRAY
} ObjType;

struct Obj {
  ObjType type;
  bool isMarked;
  struct Obj *next;
};

typedef struct {
  Obj obj;
  int arity;
  int upvalueCount;
  Chunk chunk;
  ObjString *name;
} ObjFunction;

typedef struct {
  Obj obj;
  // Start with non-pointer, see if we need it to be a pointer
  ValueArray values;
} ObjArray;

typedef struct ObjUpvalue {
  Obj obj;
  Value *location;
  Value closed;
  struct ObjUpvalue *next;
} ObjUpvalue;

typedef struct {
  Obj obj;
  ObjFunction *function;
  ObjUpvalue **upvalues;
  int upvalueCount;
} ObjClosure;

typedef struct {
  Obj obj;
  Value receiver;
  ObjClosure *method;
} ObjBoundMethod;

typedef struct {
  Obj obj;
  ObjString *name;
  Table methods;
} ObjClass;

typedef struct {
  Obj obj;
  ObjClass *klass;
  Table fields;
} ObjInstance;

typedef Value (*NativeFn)(int argCount, Value *args);

typedef struct {
  Obj obj;
  NativeFn function;
} ObjNative;

struct ObjString {
  Obj obj;
  int length;
  char *chars;
  uint32_t hash;
};

ObjFunction *newFunction();
ObjClosure *newClosure(ObjFunction *function);
ObjUpvalue *newUpvalue(Value *slot);
ObjBoundMethod *newBoundMethod(Value receiver, ObjClosure *method);
ObjClass *newClass(ObjString *name);
ObjInstance *newInstance(ObjClass *klass);
ObjNative *newNative(NativeFn function);
// Pointer lets it be null for no values
ObjArray *newArray(ValueArray *contents);
ObjString *takeString(char *chars, int length);
ObjString *copyString(const char *chars, int lenght);
void printObject(Value value);

static inline bool isObjType(Value val, ObjType type) {
  // is an object value, is the object pointer have a type of |type|
  if (!IS_OBJ(val))
    return false;

  return OBJ_TYPE(val) == type;
}

#endif
