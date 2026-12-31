--- bunny_pos
-- on the right with the title, on the left with the algorithm
local x = 0.8*(t.duringKeyframe("hello") + t.duringKeyframe("bye")) - 0.55*t.duringKeyframe("heat", "distance")
return vec3(0.857*x, -0.514*x, 0)

--- bunny_turn
return 20*math.sin(0.4*t.from_begin) + 10 - 60*t.duringKeyframe("path")

--- on_torus
return function(u, v)
  local d = 0.72 + 0.3*math.cos(v)
  local x, y = d*math.cos(u + 0.35*t.from_begin), d*math.sin(u + 0.35*t.from_begin)
  return vec3(0.75*x - 0.72, 0.75*y + 0.43, 0.75*0.3*math.sin(v))
end

--- on_curve
-- a bit outside, so the curves show
return function(u, v)
  local d = 0.72 + 0.305*math.cos(v)
  local x, y = d*math.cos(u + 0.35*t.from_begin), d*math.sin(u + 0.35*t.from_begin)
  return vec3(0.75*x - 0.72, 0.75*y + 0.43, 0.75*0.305*math.sin(v))
end

--- torus
return function(uv) return on_torus(uv.x, uv.y) end

--- pos
-- the two coordinates of the moving point
local u = (0.5*t.from_begin) % (2*math.pi)
return { pu = u, pv = 1.2 + 0.9*math.sin(3*u) }

--- along
return function(s) return on_curve(s, pv) end

--- around
return function(s) return on_curve(pu, s) end

--- walker
return on_curve(pu, pv)

-- slope:begin ripples
--- ripples
local h = param("h", 0.5, 0, 1)
local w = param("w", 12, 0, 25)
return function(p)
  local r = p:norm()
  local z = h * math.cos(w*r - 3*t.from_begin)
  return vec3(p.x, p.y, z * math.exp(-3*r^2))
end
-- slope:end ripples
