local local1 = {}
local local2, local3
LoadMesData("s0086g.msg")
local1.CLIANT = SearchUnitID(20, 8)
RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
RegistTalkInfoL("ジュノー商人", "Bughill　", "Bughill　", local1.CLIANT)
if CheckGameFlag(1811) == true and (GetChrType(1) ~= -1 and IsNoClassChange(1) == true or GetChrType(2) ~= -1 and IsNoClassChange(2) == true) then
  if CheckGameFlag(1815) == true then
    SetMes(10)
    WaitTime(0.5)
  else
    local2 = 1
    if local2 <= GetItemNum(1, 20) and local2 <= GetItemNum(1, 29) and local2 <= GetItemNum(1, 19) and local2 <= GetItemNum(1, 9) and local2 <= GetItemNum(1, 13) and local2 <= GetItemNum(1, 10) then
      SubItem(1, 20, 1)
      SubItem(1, 29, 1)
      SubItem(1, 19, 1)
      SubItem(1, 9, 1)
      SubItem(1, 13, 1)
      SubItem(1, 10, 1)
      OnGameFlag(1815)
      AddItem(22, 21, 1)
      ClearTalkInfo()
      UnloadMesData()
      ChangeScript("/script/sub03/sub_0086g2.lbn")
      return
    else
      SetMes(0)
      WaitTime(0.5)
    end
  end
else
end
ClearTalkInfo()
UnloadMesData()
