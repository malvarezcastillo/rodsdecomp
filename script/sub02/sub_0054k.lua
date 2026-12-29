local local1, local2, local3
local1 = nil
local2 = nil
local3 = nil
local local4 = {}
LoadMesData("s0054k.msg")
local4.AKARI = SearchUnitID(20, 7)
RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
RegistTalkInfoL("アカリ ", "Akari　", "Akari　", local4.AKARI)
if CheckGameFlag(1004) == true then
  SetMes(1)
  WaitTime(0.5)
elseif CheckGameFlag(1007) == true then
  SetMes(0)
  WaitTime(0.5)
else
  SetMes(2)
  WaitTime(0.5)
end
UnloadMesData()
ClearTalkInfo()
