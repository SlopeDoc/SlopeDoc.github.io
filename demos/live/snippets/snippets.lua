--- wave
local s = 4*t.from_begin
return function(p)
  local r = p:norm()
  local z = 0
  return vec3(p.x, p.y, z)
end
