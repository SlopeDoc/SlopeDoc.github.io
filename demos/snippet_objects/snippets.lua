--- wave
return function(uv)
  local z = 0.15 * math.sin(3 * uv.x + t.from_begin) * math.cos(3 * uv.y)
  return vec3(uv.x, uv.y, z)
end

--- loop
return function(s)
  return wave(vec2(0.7 * math.cos(s), 0.7 * math.sin(s)))
end

--- ball
return loop(t.from_begin)
