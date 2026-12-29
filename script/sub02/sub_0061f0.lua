LoadMesData("s0061.msg")
if CheckGameFlag(1182) == true then
  SetMes(104)
  WaitTime(0.5)
elseif CheckGameFlag(1182) == false then
  SetMes(18)
  WaitTime(0.5)
end
UnloadMesData()
