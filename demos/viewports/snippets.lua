--- ball
-- a ball that turns around the bunny
local a = 1.6*t.from_begin
return vec3(0.85*math.cos(a), 0.85*math.sin(a), 0.1 + 0.25*math.sin(a))
