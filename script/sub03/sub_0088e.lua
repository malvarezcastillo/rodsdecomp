do
  local local1 = {}
  local local2, local3, local4
  StopBgm(120)
  WaitFrame(60)
  PlayBgm(13)
  LoadMesData("s0088e.msg")

  local function GetMidpoint(unit1, unit2) -- lines 1009-1023
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    return local1.ra, local1.rb, local1.rc
  end

  local1.CLIANT_UNITID = 8
  local1.X, local1.Y, local1.Z = GetUnitPos(SearchUnitID(20, local1.CLIANT_UNITID))
  local1.Z = local1.Z + -0.25
  DispExtraCharacter(false)
  local1.ALEN = LoadUnit(20, local1.CLIANT_UNITID)
  SetUnitPos(local1.ALEN, local1.X, local1.Y, local1.Z)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("アレン ", "Allen　", "Allen　", local1.ALEN)
  local2, local3, local4 = GetUnitPos(local1.ALEN)
  SetUnitPos(0, local2 - 0.3, local3, local4 + 0.6)
  SetUnitPos(local1.ALEN, local2 - 0.6, local3, local4 + 0.4)
  SetUnitDir(0, 3)
  SetUnitDir(local1.ALEN, 1)
  DPRINT("before setting camera")
  local1.camera = GetCameraDist()
  ChangeCameraDist(110)
  EventCameraMode()
  local2, local3, local4 = GetMidpoint(0, local1.ALEN)
  SetCameraPos(local2, local3, local4 - 0.2)
  WaitTime(0.5)
  Fadein(true, false, 60)
  WaitFade()
  WaitTime(1)
  SetMes(0)
  WaitTime(0.5)
  SetMes(1)
  WaitTime(0.5)
  SetMes(2)
  WaitTime(0.5)
  SetMes(3)
  WaitTime(0.5)
  SetMes(4)
  WaitTime(0.5)
  SetMes(5)
  WaitTime(0.5)
  SetMes(6)
  WaitTime(0.5)
  SetMes(7)
  WaitTime(0.5)
  SetMes(8)
  WaitTime(0.5)
  SetMes(9)
  WaitTime(0.5)
  SetBranch(0)
  SetMes(10)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    SetMes(11)
    WaitTime(0.5)
    StartEmotion(local1.ALEN, 22)
    SetMes(12)
    WaitTime(0.5)
    EndEmotion(local1.ALEN)
    SetMes(13)
    WaitTime(0.5)
    SetMes(14)
    WaitTime(0.5)
    OnGameFlag(1802)
    SetQuestID(88)
    SetQuestTown(4)
  else
    WaitTime(0.5)
    SetMes(15)
    WaitTime(0.5)
    SetMes(16)
    WaitTime(0.5)
    SetMes(17)
    WaitTime(0.5)
    SetMes(18)
    WaitTime(0.5)
  end
  Fadeout(true, false, 0, 60)
  WaitFade()
  UnloadUnit(local1.ALEN)
  DispExtraCharacter(true)
  ClearTalkInfo()
  UnloadMesData()
  StopBgm(120)
  WaitFrame(60)
  ChangeCameraDist(local1.camera)
  WaitCameraDist()
  CharCameraMode(0)
  OnGameFlag(1801)
  UpdateOrderAble(4)
  ChangeMapDefaultPos(86, 0, 0)
  if CheckGameFlag(1802) == true then
    ChangeScript("/script/quest/bar_04.lbn")
    return
  else
    ChangeScript("/script/quest/bar_05.lbn")
    return
  end
end
