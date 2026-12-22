# Quad

**Quad** is a game engine project written in C with OpenGL and a handful of third-party libraries (see [THIRD_PARTY_NOTICES](./THIRD_PARTY_NOTICES) for details).

---

<div style="text-align: center;">
<img src="./imgs/Quad_2026_12_22.png" alt="screenshot" width="50%">
</div>

---

**Roadmap**

1. Resource management — separate CPU and GPU resources and manage them through a resource manager.
2. Model loading — add glTF support.
3. Physics — support triangle meshes and other collision shapes for non-blocky scenes,
   and avoid collapsing an imported scene into one giant AABB.
4. Simple ECS — separate assets from instances and decouple the rendering and physics loops.
5. Text rendering — render text for a simple HUD and floating text.
6. Layering — with UI rendering, scene rendering, and physics processing,
   the main loop now does a lot more; split those responsibilities into distinct layers.

Now (`a92bb863`), I have done the first step, but it is not perfect; some TODOs are not done.

After the TODOs, I think I will try the second step.

I have no longer-term plans yet. These might be done in the next 2–3 months, or maybe take longer,
but I'll try to keep this project going.

---

**Something interesting**

I like to think this project has some fun history.

It's still a standalone executable rather than a static or dynamic library: a very simple parkour/runner game.
But it actually grew out of the first game I ever wrote: shortly after I started learning graphics,
I followed The Cherno and tried to build a game engine in Java, and with it, I made a parkour game that looks a lot like this one.
That's the first bit of history I find amusing.

As for the name: I totally ripped off Quake—strike that. It's because I had previously tried to write this same engine in C + Vulkan,
and after getting the first quad on screen, a lot of my variable names and macros never changed, so the project ended up with "quad"
everywhere. I just called it Quad in the end. That Vulkan project is now collecting dust on my MacBook, but I still like the name.
A quad is something of a milestone in computer graphics: drawing with vertices and indices.

There's nothing particularly advanced here; it's just a little toy made by an ordinary student. Don't expect too much.
That said, if you genuinely like it, please leave a Star—though I doubt many people will ever see this project anyway.
