LoadMesData("s0027g.msg")
if CheckGameFlag(573) == true then
  SetMes(0)
  WaitTime(0.5)
elseif CheckGameFlag(575) == true then
  SetMes(1)
  WaitTime(0.5)
else
  SetMes(2)
  WaitTime(0.5)
end
UnloadMesData()
