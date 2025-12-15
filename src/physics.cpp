#include "physics.h"
#include "spatial.h"
#include "platonic.h"

void Physics::initialize()
{
    container = std::make_unique<Cube>(gla::vec3(0, 0, 0), gla::vec3(20, 16, 20));

    capacity = 3000;

    constraint_iterations = 4;

    // pre-allocate the requested capacity to avoid
    // possible reallocation and copying of the elements to a different memory block
    particles.reserve(capacity);

//  add_burst(capacity);
//  add_solid<Platonic::Icosahedron>();
    add_cloth(Grid(40, 40, 0.5F));
//  add_fluid(capacity, 1.0F, 500.0F, 4.0F, 5.0F);

    Spatial::initialize(capacity);
}

void Physics::update()
{
    for (const auto &particle : particles)
    {
        apply_gravity(*particle);

        // v(t + Δt) = v(t) + a(t) * Δt
        particle->velocity += particle->acceleration * Tick::fixed_delta;

        particle->predicted_position = particle->current_position + particle->velocity * Tick::fixed_delta;
    }

    for (const auto &fluid : fluids)
    {
        fluid->run();
    }

    for (const auto &particle : particles)
    {
        integrate_euler(*particle);
    }

    for (const auto &constraint : constraints)
    {
        constraint->lambda = 0.0F;
    }

    for ([[maybe_unused]] auto i{0uz}; i < constraint_iterations; i++)
    {
        for (const auto &constraint : constraints)
        {
            solve_constraint(*constraint);
        }
    }

    Spatial::create(particles, 1.0F);

    for (const auto &particle : particles | std::views::filter([](const auto &particle) { return !particle->fluid; }))
    {
        for (const auto &neighboring_particle : Spatial::query(particle->current_position))
        {
            // check if the neighbor is within range
            if (gla::vec3::squared_distance(particle->current_position, neighboring_particle->current_position) <= Spatial::cell_size * Spatial::cell_size)
            {
                process_collision(*particle, *neighboring_particle);
            }
        }
    }

    for (const auto &particle : particles)
    {
        container->apply(*particle);

        if (!particle->fixed)
        {
            // derive the particle's velocity from its position change due to constraint corrections
            particle->velocity = (particle->current_position - particle->previous_position) / Tick::fixed_delta;
        }
    }
}

void Physics::add_burst(std::size_t batch_size)
{
    // prevent overflow of the pre-allocated vector capacity
    const std::size_t available_space = particles.capacity() - particles.size();
    const std::size_t actual_batch_size = std::min(available_space, batch_size);

    const std::size_t offset = particles.size();

    particles.resize(offset + actual_batch_size);

    for (auto i{0uz}; i < actual_batch_size; i++)
    {
        particles[i + offset] = new Particle(gla::vec3(gla::random(-8.0F, 8.0F), gla::random(-4.0F, 4.0F), gla::random(-8.0F, 8.0F)));
    }
}

template <typename T>
void Physics::add_solid()
{
    const std::size_t available_space = particles.capacity() - particles.size();

    // don't add the solid if it has more vertices
    // than the available space in the vector
    if (available_space < T::vertices.size())
    {
        return;
    }

    const std::size_t offset = particles.size();

    for (const gla::vec3 &vertex : T::vertices)
    {
        particles.emplace_back(new Particle(vertex));
    }

    for (const std::pair<unsigned int, unsigned int> &edge : T::edges)
    {
        constraints.emplace_back(new Constraint(particles[edge.first + offset], particles[edge.second + offset], T::edge_length, 0.001F, true));
    }
}

void Physics::add_cloth(Grid &&grid, const Transform &transform, float constraint_compliance)
{
    const std::size_t cloth_size = grid.width * grid.height;
    const std::size_t available_space = particles.capacity() - particles.size();

    // don't add the cloth if it has more vertices
    // than the available space in the vector
    if (available_space < cloth_size)
    {
        return;
    }

    auto cloth = std::make_unique<Cloth>(std::move(grid), transform, constraint_compliance);

    // register the cloth's particles
    for (const auto &particle : cloth->particles)
    {
        particles.push_back(particle);
    }

    // register the cloth's constraints
    for (const auto &constraint : cloth->constraints)
    {
        constraints.push_back(constraint);
    }

    cloths.push_back(std::move(cloth));
}

void Physics::add_fluid(std::size_t particle_count, float smoothing_radius, float pressure_coefficient, float rest_density, float viscosity)
{
    const std::size_t available_space = particles.capacity() - particles.size();

    // don't add the fluid if it's composed of more particles
    // than the available space in the vector
    if (available_space < particle_count)
    {
        return;
    }

    auto fluid = std::make_unique<Fluid>(particle_count, smoothing_radius, pressure_coefficient, rest_density, viscosity);

    // register the particles of the fluid
    for (const auto &particle : fluid->particles)
    {
        particles.push_back(particle);
    }

    fluids.push_back(std::move(fluid));
}

void Physics::apply_gravity(Particle &particle) noexcept
{
    if (particle.fixed)
    {
        return;
    }

    particle.acceleration -= global::gravity;
}

/*
    following the Semi-implicit Euler integration formula:

        v(t + Δt) = v(t) + a(t) * Δt
        x(t + Δt) = x(t) + v(t + Δt) * Δt

    t           :: tick
    Δt          :: delta tick
    x(t)        :: current position
    v(t)        :: current velocity
    x(t + Δt)   :: next position
    v(t + Δt)   :: next velocity
    a(t)        :: acceleration
*/
void Physics::integrate_euler(Particle &particle) noexcept
{
    if (particle.fixed)
    {
        return;
    }

    // assign the particle's current position to its previous position for the next iteration
    particle.previous_position = particle.current_position;

    // v(t + Δt) = v(t) + a(t) * Δt
    // in this case, the velocity is calculated during the prediction of particle's position

    // x(t + Δt) = x(t) + v(t + Δt) * Δt
    particle.current_position += particle.velocity * Tick::fixed_delta;

    // reset the particle's acceleration for the next iteration
    particle.acceleration = gla::vec3::zero();
}

/*
    following the Verlet integration formula:

        x(t + Δt) = 2 * x(t) - x(t - Δt) + a(t) * Δt^2

    t           :: tick
    Δt          :: delta tick
    x(t)        :: current position
    x(t + Δt)   :: next position
    x(t - Δt)   :: previous position
    a(t)        :: acceleration
*/
void Physics::integrate_verlet(Particle &particle) noexcept
{
    if (particle.fixed)
    {
        return;
    }

    // store the current position before it's updated
    gla::vec3 stored_position = particle.current_position;

    // a(t) * Δt^2
    particle.acceleration *= Tick::fixed_delta * Tick::fixed_delta;

    // x(t + Δt) = 2 * x(t) - x(t - Δt) ...
    particle.current_position += particle.current_position - particle.previous_position;

    // ... + a(t) * Δt^2
    particle.current_position += particle.acceleration;

    // assign the stored position to previous position for the next iteration
    particle.previous_position = stored_position;

    // reset the particle's acceleration for the next iteration
    particle.acceleration = gla::vec3::zero();
}

/*
    note: since the acceleration is currently constant over each tick,
          this integration method has no reason to be used

    following the Runge-Kutta 4th-order (RK4) integration formula:

        v(t + Δt) = v(t) + (Δt / 6) * (k1v + 2 * k2v + 2 * k3v + k4v)
        x(t + Δt) = x(t) + (Δt / 6) * (k1x + 2 * k2x + 2 * k3x + k4x)

    t           :: tick
    Δt          :: delta tick
    x(t)        :: current position
    v(t)        :: current velocity
    x(t + Δt)   :: next position
    v(t + Δt)   :: next velocity
    a(t)        :: acceleration (treated as constant over the tick)
    kN          :: Nth position derivative sample
*/
void Physics::integrate_runge_kutta(Particle &particle) noexcept
{
    if (particle.fixed)
    {
        return;
    }

    // assign the particle's current position to its previous position for the next iteration
    particle.previous_position = particle.current_position;

    const float half_dt = Tick::fixed_delta * 0.5F;

    // acceleration is constant over the tick, so kN for velocity collapses to a(t) for all N
    const gla::vec3 k1 = particle.velocity;
    const gla::vec3 k2 = particle.velocity + particle.acceleration * half_dt;
    const gla::vec3 k3 = k2;
    const gla::vec3 k4 = particle.velocity + particle.acceleration * Tick::fixed_delta;

    // v(t + Δt) = v(t) + (Δt / 6) * (k1v + 2 * k2v + 2 * k3v + k4v)
    particle.velocity += particle.acceleration * Tick::fixed_delta;

    // x(t + Δt) = x(t) + (Δt / 6) * (k1x + 2*k2x + 2*k3x + k4x)
    particle.current_position += (Tick::fixed_delta / 6.0F) * (k1 + 2.0F * k2 + 2.0F * k3 + k4);

    // reset the particle's acceleration for the next iteration
    particle.acceleration = gla::vec3::zero();
}

void Physics::solve_constraint(Constraint &constraint) noexcept
{
    const gla::vec3 delta = constraint.p1->current_position - constraint.p0->current_position;

    const float distance = delta.length();

    // inverse masses
    const float w0 = 1.0F / constraint.p0->mass;
    const float w1 = 1.0F / constraint.p1->mass;

    const float total_mass = w0 + w1;

    if (total_mass <= 0.0F)
    {
        return;
    }

    // compliance scaled to the time step
    const float scaled_compliance = constraint.compliance / Tick::fixed_delta / Tick::fixed_delta;

    const float correction = (-(distance - constraint.rest_length) - scaled_compliance * constraint.lambda) / (total_mass + scaled_compliance);

    const gla::vec3 correction_vector = (delta / distance) * correction;

    if (!constraint.p0->fixed) constraint.p0->current_position -= correction_vector * w0;
    if (!constraint.p1->fixed) constraint.p1->current_position += correction_vector * w1;

    // update the constraint's Lagrange multiplier
    constraint.lambda += correction;
}

void Physics::process_collision(Particle &p0, Particle &p1) noexcept
{
    const gla::vec3 delta = p1.current_position - p0.current_position;

    const float tolerance = p0.radius + p1.radius;
    const float squared_distance = delta.squared_length();

    if (squared_distance > tolerance * tolerance || squared_distance <= 0.0F)
    {
        return;
    }

    const float distance = std::sqrt(squared_distance);
    const float overlap = tolerance - distance;

    const gla::vec3 correction_vector = (delta / distance) * overlap;

    const float total_mass = 1.0F / (p0.mass + p1.mass);

    if (!p0.fixed) p0.current_position -= correction_vector * p1.mass * total_mass;
    if (!p1.fixed) p1.current_position += correction_vector * p0.mass * total_mass;
}

void Physics::destroy_cloth(Cloth *cloth)
{
    // does any unique pointer in the cloths vector own the given pointer?
    auto owns_given_ptr = [cloth](const auto &cloth_unique_ptr) -> bool
    {
        return cloth_unique_ptr.get() == cloth;
    };

    // the unique pointer that owns the given pointer has not been found
    if (!std::ranges::any_of(cloths, owns_given_ptr))
    {
        return;
    }

    const std::unordered_set<Particle *> cloth_particles(cloth->particles.begin(), cloth->particles.end());
    const std::unordered_set<Constraint *> cloth_constraints(cloth->constraints.begin(), cloth->constraints.end());

    std::erase_if(particles, [&](Particle *particle) { return cloth_particles.contains(particle); });
    std::erase_if(constraints, [&](Constraint *constraint) { return cloth_constraints.contains(constraint); });

    std::erase_if(cloths, owns_given_ptr);
}

void Physics::destroy_fluid(Fluid *fluid)
{
    // does any unique pointer in the fluids vector own the given pointer?
    auto owns_given_ptr = [fluid](const auto &fluid_unique_ptr) -> bool
    {
        return fluid_unique_ptr.get() == fluid;
    };

    // the unique pointer that owns the given pointer has not been found
    if (!std::ranges::any_of(fluids, owns_given_ptr))
    {
        return;
    }

    const std::unordered_set<Particle *> fluid_particles(fluid->particles.begin(), fluid->particles.end());

    std::erase_if(particles, [&](Particle *particle) { return fluid_particles.contains(particle); });

    std::erase_if(fluids, owns_given_ptr);
}

void Physics::destroy_particle(Particle *particle)
{
    // if the given particle is part of a cloth, don't destroy it
    if (std::ranges::any_of(cloths, [&](const auto &cloth) { return std::ranges::contains(cloth->particles, particle); }))
    {
        return;
    }

    // if the given particle is part of a fluid, don't destroy it
    if (std::ranges::any_of(fluids, [&](const auto &fluid) { return std::ranges::contains(fluid->particles, particle); }))
    {
        return;
    }

    std::erase_if(particles, [particle](Particle *p) { return p == particle; });

    // if the given particle is part of a constraint, destroy that constraint too
    std::erase_if(constraints, [particle](Constraint *c) { return (c->p0 == particle) || (c->p1 == particle); });
}

void Physics::destroy_constraint(Constraint *constraint)
{
    // if the given constraint is part of a cloth, don't destroy it
    if (std::ranges::any_of(cloths, [&](const auto &cloth) { return std::ranges::contains(cloth->constraints, constraint); }))
    {
        return;
    }

    std::erase_if(constraints, [constraint](Constraint *c) { return c == constraint; });
}
