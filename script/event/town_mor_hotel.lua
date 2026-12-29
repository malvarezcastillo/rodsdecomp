LoadMesData("msg_town_morrocc_Hotel.msg")
SetMes(0)
WaitTime(0.5)
DispMoneyWindow()
SetBranch(0)
SetMes(1)
WaitTime(0.5)
EndMoneyWindow()
if GetBranchResult() == 0 then
  if GetMoney() >= 100 then
    SetMes(2)
    WaitTime(0.5)
    Fadeout(true, true, 0, 60)
    SetBgmVolume(0, 60)
    WaitFade()
    AddMoney(-100)
    UnitStatusRefresh(0)
    UnitStatusRefresh(1)
    UnitStatusRefresh(2)
    WaitFrame(30)
    PlaySe(97)
    WaitFrame(150)
    Fadein(true, true, 60)
    SetBgmVolume(127, 60)
    WaitFade()
  else
    SetMes(4)
    WaitTime(0.5)
  end
elseif GetBranchResult() == 1 then
end
SetMes(3)
WaitTime(0.5)
UnloadMesData()
