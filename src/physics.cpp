#include <algorithm>
#include <cmath>
#include <new>
#include <vector>

#include "ckphysics.h"

struct CKBody
{
    CKVector2 position = {0.0f, 0.0f};
    CKVector2 velocity = {0.0f, 0.0f};
    CKVector2 force = {0.0f, 0.0f};
    float width = 1.0f;
    float height = 1.0f;
    float mass = 1.0f;
    float restitution = 0.0f;
    float inverse_mass = 1.0f;
    CKBodyType type = CK_BODY_DYNAMIC;
};

namespace
{
    bool initialized = false;
    CKVector2 gravity = {0.0f, 980.0f};
    std::vector<CKBody *> bodies;

    float dot(CKVector2 a, CKVector2 b)
    {
        return a.x * b.x + a.y * b.y;
    }

    void resolve_collision(CKBody *a, CKBody *b)
    {
        const float overlap_x = (a->width + b->width) * 0.5f -
            std::fabs(a->position.x - b->position.x);
        const float overlap_y = (a->height + b->height) * 0.5f -
            std::fabs(a->position.y - b->position.y);

        if (overlap_x <= 0.0f || overlap_y <= 0.0f)
            return;

        if (a->inverse_mass + b->inverse_mass == 0.0f)
            return;

        CKVector2 normal;
        float penetration;

        if (overlap_x < overlap_y)
        {
            normal = {a->position.x < b->position.x ? -1.0f : 1.0f, 0.0f};
            penetration = overlap_x;
        }
        else
        {
            normal = {0.0f, a->position.y < b->position.y ? -1.0f : 1.0f};
            penetration = overlap_y;
        }

        const float inverse_mass_sum = a->inverse_mass + b->inverse_mass;
        const float correction = std::max(penetration - 0.001f, 0.0f) *
            0.8f / inverse_mass_sum;

        a->position.x += normal.x * correction * a->inverse_mass;
        a->position.y += normal.y * correction * a->inverse_mass;
        b->position.x -= normal.x * correction * b->inverse_mass;
        b->position.y -= normal.y * correction * b->inverse_mass;

        CKVector2 relative_velocity = {
            a->velocity.x - b->velocity.x,
            a->velocity.y - b->velocity.y
        };

        const float velocity_along_normal = dot(relative_velocity, normal);

        if (velocity_along_normal > 0.0f)
            return;

        const float restitution = std::min(a->restitution, b->restitution);
        const float impulse = -(1.0f + restitution) *
            velocity_along_normal / inverse_mass_sum;

        a->velocity.x += normal.x * impulse * a->inverse_mass;
        a->velocity.y += normal.y * impulse * a->inverse_mass;
        b->velocity.x -= normal.x * impulse * b->inverse_mass;
        b->velocity.y -= normal.y * impulse * b->inverse_mass;
    }

    void integrate(float delta_time)
    {
        for (CKBody *body : bodies)
        {
            if (body->type != CK_BODY_DYNAMIC)
                continue;

            body->velocity.x += (gravity.x + body->force.x * body->inverse_mass) * delta_time;
            body->velocity.y += (gravity.y + body->force.y * body->inverse_mass) * delta_time;

            body->position.x += body->velocity.x * delta_time;
            body->position.y += body->velocity.y * delta_time;
        }

        for (size_t i = 0; i < bodies.size(); i++)
        {
            for (size_t j = i + 1; j < bodies.size(); j++)
                resolve_collision(bodies[i], bodies[j]);
        }
    }
}

extern "C" {

int ckphysics_init(void)
{
    if (initialized)
        return 0;

    gravity = {0.0f, 980.0f};
    initialized = true;

    return 0;
}

void ckphysics_shutdown(void)
{
    for (CKBody *body : bodies)
        delete body;

    bodies.clear();
    initialized = false;
}

void ckphysics_set_gravity(CKVector2 value)
{
    gravity = value;
}

CKBody *ckphysics_body_create(const CKBodyDesc *desc)
{
    if (!initialized || !desc ||
        !std::isfinite(desc->position.x) || !std::isfinite(desc->position.y) ||
        !std::isfinite(desc->width) || !std::isfinite(desc->height) ||
        !std::isfinite(desc->mass) || !std::isfinite(desc->restitution) ||
        desc->width <= 0.0f || desc->height <= 0.0f ||
        (desc->type != CK_BODY_STATIC && desc->type != CK_BODY_DYNAMIC))
        return nullptr;

    if (desc->type == CK_BODY_DYNAMIC && desc->mass <= 0.0f)
        return nullptr;

    CKBody *body = new (std::nothrow) CKBody;

    if (!body)
        return nullptr;

    body->position = desc->position;
    body->width = desc->width;
    body->height = desc->height;
    body->type = desc->type;
    body->mass = desc->type == CK_BODY_STATIC ? 0.0f : desc->mass;
    body->inverse_mass = desc->type == CK_BODY_STATIC ? 0.0f : 1.0f / desc->mass;
    body->restitution = std::clamp(desc->restitution, 0.0f, 1.0f);

    try
    {
        bodies.push_back(body);
    }
    catch (...)
    {
        delete body;
        return nullptr;
    }

    return body;
}

void ckphysics_body_destroy(CKBody *body)
{
    if (!body)
        return;

    auto it = std::find(bodies.begin(), bodies.end(), body);

    if (it == bodies.end())
        return;

    delete *it;
    bodies.erase(it);
}

void ckphysics_body_set_velocity(CKBody *body, CKVector2 velocity)
{
    if (!body || body->type != CK_BODY_DYNAMIC)
        return;

    body->velocity = velocity;
}

void ckphysics_body_apply_force(CKBody *body, CKVector2 force)
{
    if (!body || body->type != CK_BODY_DYNAMIC)
        return;

    body->force.x += force.x;
    body->force.y += force.y;
}

CKVector2 ckphysics_body_get_position(const CKBody *body)
{
    return body ? body->position : CKVector2{0.0f, 0.0f};
}

CKVector2 ckphysics_body_get_velocity(const CKBody *body)
{
    return body ? body->velocity : CKVector2{0.0f, 0.0f};
}

void ckphysics_step(float delta_time)
{
    if (!initialized || !std::isfinite(delta_time) || delta_time <= 0.0f)
        return;

    delta_time = std::min(delta_time, 0.25f);

    const float fixed_step = 1.0f / 60.0f;
    int steps = static_cast<int>(std::ceil(delta_time / fixed_step));
    steps = std::clamp(steps, 1, 8);

    const float substep = delta_time / static_cast<float>(steps);

    for (int i = 0; i < steps; i++)
        integrate(substep);

    for (CKBody *body : bodies)
        body->force = {0.0f, 0.0f};
}

}
