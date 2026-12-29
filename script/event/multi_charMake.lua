LoadMesData("multi_00.msg")
local local1 = 0
SetMes(2)
WaitTime(0.5)
while local1 == 0 do
  SetBranchSelect(2)
  if GetBranchResult() == 0 then
    UnloadMesData()
    Fadeout(true, true, 0, 30)
    WaitFade()
    MultiStart(2)
    LoadMesData("multi_00.msg")
    Fadein(true, true, 30)
    WaitFade()
  elseif GetBranchResult() == 1 then
    UnloadMesData()
    Fadeout(true, true, 0, 30)
    WaitFade()
    MultiStart(3)
    LoadMesData("multi_00.msg")
    Fadein(true, true, 30)
    WaitFade()
  elseif GetBranchResult() == 2 then
    SetMes(3)
    WaitTime(0.5)
    UnloadMesData()
    local1 = 1
  end
end
