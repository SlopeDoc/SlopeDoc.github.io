--- trefoil
-- a knot standing on the floor
return function(s)
  local k = 0.24
  return vec3(k*(math.sin(s) + 2*math.sin(2*s)),
              -0.8*k*math.sin(3*s),
              k*(math.cos(s) - 2*math.cos(2*s)))
end

--- turn
-- one turn in 12 seconds, the length of the video
return 30*t.from_begin
