#ifndef CKPHYSICS_H
#define CKPHYSICS_H

#ifdef __cplusplus
extern "C" {
#endif

typedef struct CKBody CKBody;

typedef struct CKVector2
{
    float x;
    float y;
} CKVector2;

typedef enum CKBodyType
{
    CK_BODY_STATIC = 0,
    CK_BODY_DYNAMIC = 1
} CKBodyType;

typedef struct CKBodyDesc
{
    CKVector2 position;
    float width;
    float height;
    float mass;
    float restitution;
    CKBodyType type;
} CKBodyDesc;

int ckphysics_init(void);
void ckphysics_shutdown(void);

void ckphysics_set_gravity(CKVector2 gravity);

CKBody *ckphysics_body_create(const CKBodyDesc *desc);
void ckphysics_body_destroy(CKBody *body);

void ckphysics_body_set_velocity(CKBody *body, CKVector2 velocity);
void ckphysics_body_apply_force(CKBody *body, CKVector2 force);

CKVector2 ckphysics_body_get_position(const CKBody *body);
CKVector2 ckphysics_body_get_velocity(const CKBody *body);

void ckphysics_step(float delta_time);

#ifdef __cplusplus
}
#endif

#endif
