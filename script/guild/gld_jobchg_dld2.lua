LoadMesData("msg_dld_guild.msg")
SetMes(0)
WaitTime(0.5)
if ChkUnarmAllEquipment(0) == true then
  SetBranch(0)
  SetMes(1)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    if GetJobLevel(0) >= 10 or GetJob(0) ~= 0 then
      SetBranch(0)
      if GetJob(0) == 0 then
        SetMes(4)
      else
        SetMes(7)
      end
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
        JobChange(0, 16)
        HideParty(0, false, false)
        UnitStatusRefresh(0)
        SetUnitPos(0, local1, local2, local3)
        Fadein(true, false, 80)
        WaitTime(0.5)
        PlaySe(96)
        WaitFade()
        SetMes(6)
        WaitTime(0.5)
      else
        SetMes(3)
        WaitTime(0.5)
      end
    else
      SetMes(5)
      WaitTime(0.5)
    end
  else
    SetMes(3)
    WaitTime(0.5)
  end
else
  SetMes(2)
  WaitTime(0.5)
end
UnloadMesData()
