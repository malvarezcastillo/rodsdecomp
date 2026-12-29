do
  local local1 = {}
  local local2, local3, local4
  StopBgm(120)
  WaitFrame(60)
  PlayBgm(13)
  LoadMesData("s0026e.msg")

  local function GetMidpoint(unit1, unit2) -- lines 1013-1027
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    return local1.ra, local1.rb, local1.rc
  end

  local1.CLIANT_UNITID = 10
  local1.X, local1.Y, local1.Z = GetUnitPos(SearchUnitID(20, local1.CLIANT_UNITID))
  local1.Z = local1.Z + -0.25
  DispExtraCharacter(false)
  local1.GORDON = LoadUnit(20, 89)
  SetUnitPos(local1.GORDON, local1.X, local1.Y, local1.Z)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("ゴードン ", "Gordon　", "Gordon　", local1.GORDON, 110)
  local2, local3, local4 = GetUnitPos(local1.GORDON)
  SetUnitPos(0, local2 + 0.3, local3, local4 + 0.2)
  SetUnitDir(0, 3)
  SetUnitDir(local1.GORDON, 1)
  DPRINT("before setting camera")
  local1.camera = GetCameraDist()
  ChangeCameraDist(110)
  EventCameraMode()
  local2, local3, local4 = GetMidpoint(0, local1.GORDON)
  SetCameraPos(local2, local3, local4 - 0.2)
  WaitTime(0.5)
  Fadein(true, false, 60)
  WaitFade()
  local1.RAND = GetRandF(0, 3)
  SetMes(0)
  WaitTime(0.5)
  StartEmotion(0, 10)
  PlaySe(55)
  WaitTime(1.5)
  EndEmotion(0)
  SetMes(1)
  WaitTime(0.5)
  SetMes(2)
  WaitTime(0.5)
  StartAutoEmotion(0, 1, 1)
  PlaySe(54)
  WaitTime(1)
  SetMes(3)
  WaitTime(0.5)
  SetBranch(0)
  SetMes(4)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    StartAutoEmotion(0, 16, 1)
    PlaySe(55)
    WaitTime(1)
    SetMes(5)
    WaitTime(0.5)
    if 1 > local1.RAND then
      SetMes(6)
      WaitTime(0.5)
      OnGameFlag(566)
      OffGameFlag(567)
      OffGameFlag(568)
    elseif local1.RAND < 2 then
      SetMes(7)
      WaitTime(0.5)
      OffGameFlag(566)
      OnGameFlag(567)
      OffGameFlag(568)
    else
      SetMes(8)
      WaitTime(0.5)
      OffGameFlag(566)
      OffGameFlag(567)
      OnGameFlag(568)
    end
    SetMes(9)
    WaitTime(0.5)
    if 1 > local1.RAND then
      SetMes(10)
      WaitTime(0.5)
    elseif local1.RAND < 2 then
      SetMes(11)
      WaitTime(0.5)
    else
      SetMes(12)
      WaitTime(0.5)
    end
    OnGameFlag(563)
  else
    SetMes(13)
    WaitTime(0.5)
    SetMes(14)
    WaitTime(0.5)
    StartAutoEmotion(local1.GORDON, 0, 1, 106)
    PlaySe(41)
    WaitTime(1)
    SetMes(15)
    WaitTime(0.5)
    StartEmotion(local1.GORDON, 22, 106)
    SetMes(16)
    WaitTime(0.5)
    WaitTime(0.5)
    StartEmotion(0, 10)
    PlaySe(55)
    WaitTime(1.5)
    EndEmotion(0)
  end
  Fadeout(true, false, 0, 60)
  WaitFade()
  EndEmotion(local1.GORDON)
  UnloadUnit(local1.GORDON)
  DispExtraCharacter(true)
  ClearTalkInfo()
  UnloadMesData()
  StopBgm(120)
  WaitFrame(60)
  ChangeCameraDist(local1.camera)
  WaitCameraDist()
  CharCameraMode(0)
  OnGameFlag(562)
  SetQuestID(26)
  UpdateOrderAble(4)
  ChangeMapDefaultPos(86, 0, 0)
  if CheckGameFlag(563) == true then
    ChangeScript("/script/quest/bar_04.lbn")
    return
  else
    ChangeScript("/script/quest/bar_05.lbn")
    return
  end
end
