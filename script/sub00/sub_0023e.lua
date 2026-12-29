Fadeout(true, true, 0, 60)
WaitFade()
do
  local local1 = {}
  local local2, local3, local4
  StopBgm(120)
  WaitFrame(60)
  PlayBgm(13)
  LoadMesData("s0023e.msg")

  local function GetMidpoint(unit1, unit2) -- lines 1019-1033
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    return local1.ra, local1.rb, local1.rc
  end

  local function MoveCameraBetween(unit1, unit2, duration) -- lines 1037-1049
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.a = (local1.a + local1.aa) / 2
    local1.b = (local1.b + local1.bb) / 2
    local1.c = (local1.c + local1.cc) / 2
    MoveCamera(duration, local1.a, local1.b, local1.c + -0.25)
  end

  local1.UNITID = 87
  local1.X, local1.Y, local1.Z = GetUnitPos(SearchUnitID(20, local1.UNITID))
  local1.Z = local1.Z + -0.25 + 0.25
  local1.X = local1.X - 0.2
  DispExtraCharacter(false)
  local1.JIRO = LoadUnit(20, local1.UNITID)
  SetUnitPos(local1.JIRO, local1.X, local1.Y, local1.Z)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("ジロー ", "Jiro　", "Jiro　", local1.JIRO)
  local2, local3, local4 = GetUnitPos(local1.JIRO)
  SetUnitPos(0, local2 + 0.35, local3, local4 + 0.35)
  SetUnitDir(0, 3)
  SetUnitDir(local1.JIRO, 1)
  DPRINT("before setting camera")
  local1.camera = GetCameraDist()
  ChangeCameraDist(130)
  EventCameraMode()
  local2, local3, local4 = GetMidpoint(0, local1.JIRO)
  SetCameraPos(local2, local3, local4 - 0.4)
  WaitTime(0.5)
  Fadein(true, false, 60)
  WaitFade()
  SetMes(0)
  WaitTime(0.5)
  StartEmotion(0, 1, 96, true)
  SetMes(1)
  WaitTime(0.5)
  EndEmotion(0)
  SetMes(2)
  WaitTime(0.5)
  StartEmotion(0, 0, 96, true)
  SetMes(3)
  WaitTime(0.5)
  EndEmotion(0)
  SetMes(4)
  WaitTime(0.5)
  StartAutoEmotion(0, 0, 0.5)
  WaitTime(0.5)
  MoveUnit(0, -0.1, 0, -0.1, true)
  SetMes(5)
  WaitTime(0.5)
  WaitMoveUnit(0)
  MoveCameraBetween(0, local1.JIRO, 30)
  SetMes(6)
  WaitTime(0.5)
  SetMes(7)
  WaitTime(0.5)
  SetMes(8)
  WaitTime(0.5)
  StartAutoEmotion(0, 2, 1)
  SetMes(9)
  WaitTime(0.5)
  SetMes(10)
  WaitTime(0.5)
  SetMes(11)
  WaitTime(0.5)
  SetBranch(0)
  SetMes(12)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    SetMes(13)
    WaitTime(0.5)
    SetMes(14)
    WaitTime(0.5)
    SetMes(15)
    WaitTime(0.5)
    SetQuestID(23)
    SetQuestTown(5)
    OnGameFlag(610)
  else
    SetMes(16)
    WaitTime(0.5)
    SetMes(17)
    WaitTime(0.5)
  end
  Fadeout(true, false, 0, 60)
  WaitFade()
  OnGameFlag(609)
  UnloadUnit(local1.JIRO)
  DispExtraCharacter(true)
  ClearTalkInfo()
  UnloadMesData()
  StopBgm(120)
  WaitFrame(60)
  PlayBgm(2)
  ChangeCameraDist(local1.camera, 1)
  WaitCameraDist()
  CharCameraMode(0)
  Fadein(true, true, 60)
  WaitFade()
end
