LoadMesData("s0019f.msg")
if CheckGameFlag(540) == true then
  SetMes(1)
  WaitTime(0.5)
else
  SetMes(0)
  WaitTime(0.5)
end
UnloadMesData()
