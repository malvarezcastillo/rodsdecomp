local local1 = {}
local local2, local3, local4
LoadMesData("s0090k.msg")
local1.KNIGHTINFO = SearchUnitID(20, 35)
RegistTalkInfoL("騎士団員", "Examiner　", "Examiner　", local1.KNIGHTINFO)
OnGameFlag(4000)
if CheckGameFlag(1847) == true then
  SetMes(2)
  WaitTime(0.5)
elseif CheckGameFlag(1844) == true then
  SetMes(1)
  WaitTime(0.5)
elseif CheckGameFlag(1843) == true then
  SetMes(0)
  WaitTime(0.5)
end
OffGameFlag(4000)
ClearTalkInfo()
UnloadMesData()
