local local1 = {}
LoadMesData("s0075g.msg")
local1.CLIANT = SearchUnitID(20, 7)
RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
RegistTalkInfoL("商人", "Merchant　", "Merchant　", local1.CLIANT)
if GetQuestID() ~= -1 and GetQuestID() ~= 75 then
  SetMes(64)
  WaitTime(0.5)
elseif GetChrType(1) ~= -1 and IsNoClassChange(1) == true and GetChrType(2) == -1 then
  if CheckGameFlag(1540) == true then
    SetMes(64)
    WaitTime(0.5)
  elseif CheckGameFlag(1539) == true and GetItemNum(1, 11) >= 5 then
    ChangeScript("/script/sub03/sub_0075g2.lbn")
    return
  elseif CheckGameFlag(1539) == true then
    SetMes(40)
    WaitTime(0.5)
    SetMes(41)
    WaitTime(0.5)
  elseif CheckGameFlag(1538) == true and GetItemNum(1, 21) >= 15 then
    ChangeScript("/script/sub03/sub_0075g2.lbn")
    return
  elseif CheckGameFlag(1538) == true then
    SetMes(27)
    WaitTime(0.5)
    SetMes(28)
    WaitTime(0.5)
  elseif CheckGameFlag(1535) == true then
    ChangeScript("/script/sub03/sub_0075g2.lbn")
    return
  else
    SetMes(64)
    WaitTime(0.5)
  end
else
  SetMes(64)
  WaitTime(0.5)
end
UnloadMesData()
