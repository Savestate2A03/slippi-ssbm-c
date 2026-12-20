#ifndef MEX_H_OBJ
#define MEX_H_OBJ

#include "datatypes.h"
#include "gx.h"

#define JOBJ_HIDDEN (1 << 4) // 0x00000010
#define AOBJ_LOOP (1 << 29)  // 0x20000000

typedef enum ForEachAnimFlag //  (used for JOBJ_ForEachAnim)
{
  AOBJFLAG_TOBJ = 0x400
} ForEachAnimFlag;

struct HSD_Obj {
  HSD_ClassInfo* parent;    // 0x0
  s16 ref_count;            // 0x4
  s16 ref_count_individual; // 0x6
};

typedef void (*GObjProcCallback)(GOBJ* gobj);
typedef void (*GObjUserDataDestructor)(void* data);

struct GOBJ {
  short entity_class;                         // 0x0
  char p_link;                                // 0x2, used to classify similar gobjs together.
  char gx_link;                               // 0x3. 0-63 are gx. 64+ are reserved for camera objects
  char p_priority;                            // 0x4
  char gx_pri;                                // 0x5
  char obj_kind;                              // 0x6
  char data_kind;                             // 0x7
  GOBJ* next;                                 // 0x8
  GOBJ* previous;                             // 0xC
  GOBJ* nextOrdered;                          // 0x10
  GOBJ* previousOrdered;                      // 0x14
  GOBJProc* proc;                             // 0x18
  void (*gx_cb)();                            // 0x1C
  u64 cobj_links;                             // 0x20. this is used to know which gobjs to render
  void* hsd_object;                           // 0x28
  void* userdata;                             // 0x2C
  GObjUserDataDestructor destructor_function; // 0x30
  int unk_linked_list;                        // 0x34
};

struct TOBJ {
  HSD_Obj parent;
  TOBJ* next;
  u32 id;                           // GXTexMapID
  u32 src;                          // GXTexGenSrc 0x10
  u32 mtxid;                        // 0x14
  Vec4 rotate;                      // 0x18
  Vec3 scale;                       // 0x28
  Vec3 translate;                   // 0x34
  u32 wrap_s;                       // 0x40 GXTexWrapMode
  u32 wrap_t;                       // 0x44 GXTexWrapMode
  u8 repeat_s;                      // 0x48
  u8 repeat_t;                      // 0x49
  u16 anim_id;                      // 0x4A
  u32 flags;                        // 0x4C
  f32 blending;                     // 0x50
  u32 magFilt;                      // 0x54 GXTexFilter
  struct _HSD_ImageDesc* imagedesc; // 0x58
  struct _HSD_Tlut* tlut;           // 0x5C
  struct _HSD_TexLODDesc* lod;      // 0x60
  AOBJ* aobj;                       // 0x64
  struct _HSD_ImageDesc** imagetbl; // 0x68
  struct _HSD_Tlut** tluttbl;       // 0x6C
  int tlut_no;                      // 0x70
  Mtx mtx;                          // 0x74
  u32 coord;                        // GXTexCoordID
  struct _HSD_TObjTev* tev;
};

struct MOBJ {
  int* parent;
  u32 rendermode;
  TOBJ* tobj;            // 0x8
  HSD_Material* mat;     // 0xC
  struct HSD_PEDesc* pe; // 0x10
  AOBJ* aobj;            // 0x14
  struct _HSD_TExpTevDesc* tevdesc;
  union _HSD_TExp* texp;

  struct _HSD_TObj* tobj_toon;
  struct _HSD_TObj* tobj_gradation;
  struct _HSD_TObj* tobj_backlight;
  f32 z_offset;
};

// Keep this type complete for GCC alias analysis in CreateAndOpenChatWindow.
struct JOBJDesc {
  char* class_name;       // 0x00
  u32 flags;              // 0x04
  struct JOBJDesc* child; // 0x08
  struct JOBJDesc* next;  // 0x0C
  union {
    struct _HSD_DObjDesc* dobjdesc;
    struct _HSD_Spline* spline;
    struct _HSD_SList* ptcl;
  } u;                            // 0x10
  Vec3 rotation;                  // 0x14 - 0x1C
  Vec3 scale;                     // 0x20 - 0x28
  Vec3 position;                  // 0x2C - 0x34
  Mtx mtx;                        // 0x38
  struct _HSD_RObjDesc* robjdesc; // 0x3C
};

struct DOBJ {
  int parent;
  DOBJ* next; // 0x04
  MOBJ* mobj; // 0x08
  POBJ* pobj; // 0x0C
  AOBJ* aobj; // 0x10
  u32 flags;  // 0x14
  u32 unk;
};

struct JOBJ {
  HSD_Obj object; // 0x0
  JOBJ* sibling;  // 0x08 (this is actually called next)
  JOBJ* parent;   // 0x0C (this is actually called prev)
  JOBJ* child;    // 0x10
  int flags;      // 0x14
  DOBJ* dobj;     // 0x18
  Vec4 rot;       // 0x1C 0x20 0x24 0x28
  Vec3 scale;     // 0x2C
  Vec3 trans;     // 0x38
  Mtx rotMtx;     // 0x44
  Vec3* VEC;      // 0x74
  Mtx* MTX;       // 0x78
  AOBJ* aobj;     // 0x7C
  int* RObj;      // 0x80
  JOBJDesc* desc; // 0x84
};

struct _HSD_ImageDesc {
  void* img_ptr;
  u16 width;
  u16 height;
  u32 format;
  u32 mipmap;
  f32 minLOD;
  f32 maxLOD;
};

struct JOBJSet {
  JOBJDesc* jobj;
  void** animjoint;
  void** matanimjoint;
  void** shapeaninjoint;
};

void JOBJ_SetMtxDirtySub(JOBJ* jobj);
JOBJ* JOBJ_LoadJoint(JOBJDesc* joint);
void JOBJ_AddChild(JOBJ* parent, JOBJ* child);
void JOBJ_SetFlagsAll(JOBJ* joint, int flags);
void JOBJ_ForEachAnim(JOBJ* joint, int unk, ForEachAnimFlag flags, void* cb, int argkind,
                      ...); // argkind specifies how to pop args off the va_list
void JOBJ_AnimAll(JOBJ* joint);
void JOBJ_RemoveAnimAll(JOBJ* joint);
void JOBJ_ReqAnimAll(JOBJ* joint, float unk);
void JOBJ_AttachPosition(JOBJ* to_attach, JOBJ* attach_to);
GOBJ* JOBJ_LoadSet(int is_hidden, JOBJSet* set, int anim_id, float frame, int p_link, int gx_link, int is_add_anim,
                   void* cb);                                // 8019035c
void JOBJ_AddSetAnim(JOBJ* jobj, JOBJSet* set, int anim_id); // 8016895c

void AOBJ_ReqAnim(int* aobj, float unk);
void AOBJ_StopAnim(AOBJ* aobj);
void AOBJ_SetFlags(AOBJ* aobj, int flags);

COBJ* COBJ_LoadDesc(COBJDesc* cobj);
int CObj_SetCurrent(COBJ* cobj);
void CObj_SetEraseColor(int r, int g, int b, int a);
void CObj_EraseScreen(COBJ* cobj, GXBool color_update_enable, GXBool alpha_update_enable, GXBool depth_update_enable);
void CObj_RenderGXLinks(GOBJ* gobj, int render_mode);
void CObj_EndCurrent();
LOBJ* LObj_LoadAll(LightGroup** list);
HSD_Fog* Fog_LoadDesc(HSD_FogDesc* fogdesc);

GOBJ* GObj_Create(int entity_class, int p_link, int p_priority);
void GObj_Destroy(GOBJ* gobj);
void GObj_AddGXLink(GOBJ* gobj, void* cb, int gx_link, int gx_pri);
GOBJProc* GObj_AddProc(GOBJ* gobj, GObjProcCallback callback, u8 priority);
void GObj_RemoveProc(GOBJ* gobj);
void GObj_AddObject(GOBJ* gobj, u8 obj_kind, void* object);
void GObj_AddUserData(GOBJ* gobj, u8 userDataKind, GObjUserDataDestructor destructor, void* userData);
void GOBJ_InitCamera(GOBJ* gobj, void* cb, int gx_pri);
void GObj_Anim(GOBJ* gobj);

void MOBJ_SetFlags(MOBJ* mobj, u32 flags);
void MOBJ_ClearFlags(MOBJ* mobj, u32 flags);

void GXLink_Common(GOBJ* gobj, int pass);
void GXLink_LObj(GOBJ* gobj, int pass);
void GXLink_Fog(GOBJ* gobj, int pass);

#endif
