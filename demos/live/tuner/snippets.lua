--- deform
local radius = param("radius", 0.5, 0.1, 1.5)   -- a slider
local nose   = vec3(0, -0.7, 0.18)
local pull   = handle - nose                    -- handle and falloff come from C++
local smooth = falloff == 1                     -- 0 is linear, 1 is smooth

return function(x)                              -- called on each vertex
  local r = math.min((x - nose):norm() / radius, 1)
  local w = smooth and (1 - r * r)^2 or 1 - r
  return x + w * pull
end
