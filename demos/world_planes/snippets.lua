--- angle
return 0.8 * math.sin(t.from_begin)

--- p
-- a point moving on the unit sphere, so it is also the normal
return vec3(0.8 * math.cos(angle), 0.8 * math.sin(angle), 0.6)

--- e1
return vec3(-math.sin(angle), math.cos(angle), 0)

--- e2
return p:cross(e1)

--- label
return 1.01 * p + 0.3 * e2

--- width
return 0.25 * e1

--- sphere
return function(uv)
  local r = math.cos(uv.y)
  return vec3(r * math.cos(uv.x), r * math.sin(uv.x), math.sin(uv.y))
end

--- plane
return function(uv) return p + uv.x * e1 + uv.y * e2 end
