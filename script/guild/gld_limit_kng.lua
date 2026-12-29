LoadMesData("msg_kng_guild.msg")
if GetJobLevel(0) >= 30 and GetBaseLevel(0) >= 30 then
  if ChkUnarmAllEquipment(0) == true then
    SetBranch(0)
    SetMes(9)
    WaitTime(0.5)
    if GetBranchResult() == 0 then
      SetBranch(0)
      SetMes(10)
      WaitTime(0.5)
      if GetBranchResult() == 0 then
        local local1, local2, local3 = GetUnitPos(0)
        local local4 = local2 + 0.6
        local local5 = local3 + 1
        CreateEffect(local1, local4, local5, 2, 262)
        WaitTime(1)
        Fadeout(true, false, 1, 80)
        WaitFade()
        HideParty(0, true, false)
        JobChange(0, 0)
        HideParty(0, false, false)
        UnitStatusRefresh(0)
        SetUnitPos(0, local1, local2, local3)
        Fadein(true, false, 80)
        WaitTime(0.5)
        PlaySe(96)
        WaitFade()
        SetMes(11)
        WaitTime(0.5)
      else
        SetMes(3)
        WaitTime(0.5)
      end
    else
      SetMes(3)
      WaitTime(0.5)
    end
  else
    SetMes(8)
    WaitTime(0.5)
  end
else
  SetMes(8)
  WaitTime(0.5)
end
UnloadMesData()
