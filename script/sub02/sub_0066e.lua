Fadeout(true, true, 0, 60)
WaitFade()
do
  local local1 = 0
  local local2 = 0
  ChangeMap(39, 0, 0)
  local local3 = {}
  local local4, local5, local6

  local function MoveCameraToUnit(unit, duration) -- lines 1015-1019
    local3.a1, local3.b1, local3.c1 = GetUnitPos(unit)
    MoveCamera(duration, local3.a1, local3.b1, local3.c1 + -0.25)
  end

  local function MoveCameraBetween(unit1, unit2, duration) -- lines 1023-1035
    local3.a, local3.b, local3.c = GetUnitPos(unit1)
    local3.aa, local3.bb, local3.cc = GetUnitPos(unit2)
    local3.ra = (local3.a + local3.aa) / 2
    local3.rb = (local3.b + local3.bb) / 2
    local3.rc = (local3.c + local3.cc) / 2
    MoveCamera(duration, local3.ra, local3.rb, local3.rc + -0.25)
  end

  local function SetCameraToUnit(unit) -- lines 1039-1045
    EventCameraMode()
    local3.a, local3.b, local3.c = GetUnitPos(unit)
    SetCameraPos(local3.a, local3.b, local3.c + -0.25)
  end

  local function TurnToUnit(unit, target) -- lines 1049-1079
    local3.x1, local3.y1, local3.z1 = GetUnitPos(unit)
    local3.x2, local3.y2, local3.z2 = GetUnitPos(target)
    if local3.z1 <= local3.z2 then
      if local3.x1 <= local3.x2 then
        SetUnitDir(unit, 1)
      else
        SetUnitDir(unit, 0)
      end
    elseif local3.x1 <= local3.x2 then
      SetUnitDir(unit, 2)
    else
      SetUnitDir(unit, 3)
    end
  end

  DispExtraCharacter(false)
  local3.DAN = LoadUnit(21, 92)
  local3.SOGUARD = LoadUnit(20, 12)
  local3.x, local3.y, local3.z = 0.8600000000000001, 0.0078, -0.32
  SetUnitPos(0, local3.x - 0.3, local3.y, local3.z + 0.4)
  SetUnitPos(local3.SOGUARD, local3.x, local3.y, local3.z)
  SetUnitPos(local3.DAN, local3.x + 0.2, local3.y, local3.z + 0.2)
  TurnToUnit(0, local3.SOGUARD)
  TurnToUnit(local3.SOGUARD, local3.DAN)
  TurnToUnit(local3.DAN, local3.SOGUARD)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("ダン ", "Dan　", "Dan　", local3.DAN)
  RegistTalkInfoL("ソガード ", "Sogard　", "Sogard　", local3.SOGUARD)
  local3.camera = GetCameraDist()
  EventCameraMode()
  ChangeCameraDist(130, 1)
  MoveCameraBetween(local3.SOGUARD, local3.DAN, 1)
  LoadMesData("s0066.msg")
  Fadein(true, false, 60)
  WaitFade()
  StartAutoEmotion(local3.SOGUARD, 0, 1)
  PlaySe(41)
  WaitTime(1)
  SetMes(26)
  WaitTime(0.5)
  SetMes(27)
  WaitTime(0.5)
  SetMes(28)
  WaitTime(0.5)
  MoveCameraBetween(local3.SOGUARD, 0, 30)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(29)
  WaitTime(0.5)
  TurnToUnit(local3.SOGUARD, 0)
  SetMes(30)
  WaitTime(0.5)
  TurnToUnit(local3.DAN, 0)
  StartAutoEmotion(local3.DAN, 0, 1)
  PlaySe(41)
  WaitTime(1)
  SetMes(31)
  WaitTime(0.5)
  StartAutoEmotion(0, 0, 1)
  PlaySe(41)
  WaitTime(1)
  WaitTime(1)
  SetMes(32)
  WaitTime(0.5)
  SetMes(33)
  WaitTime(0.5)
  SetBranch(0)
  SetMes(34)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    if 0 >= GetInviteLimitNum() then
      SetMes(36)
      WaitTime(0.5)
      SetMes(37)
      WaitTime(0.5)
      OnGameFlag(1412)
    else
      SetMes(38)
      WaitTime(0.5)
      SetMes(39)
      WaitTime(0.5)
      SetBgmVolume(0, 30)
      WaitFrame(30)
      PlaySe(45)
      SetMesAsync(40)
      WaitTime(3.6)
      SetBgmVolume(127, 30)
      WaitMes()
      WaitTime(0.5)
      SetMes(41)
      WaitTime(0.5)
      OnGameFlag(1413)
      local1 = GuildPartyIn(24)
      local2 = 1
    end
  else
    SetMes(35)
    WaitTime(0.5)
    OnGameFlag(1412)
  end
  Fadeout(true, true, 0, 60)
  WaitFade()
  if local2 == 1 then
    local local11 = 0
    local local12 = 0
    local12 = GetChrType(2)
    if local12 ~= -1 then
      local11 = 1
      PartyOut(2)
    end
    PartyIn(2, local1)
    LevelUp(2, 19, 1)
    LevelUp(2, 29, 0)
    PartyOut(2)
    if local11 == 1 then
      PartyIn(2, local12)
    end
  end
  SetQuestID(-1)
  SetQuestTown(-1)
  AddClearQuestCnt()
  AddGuildFame(50)
  OnGameFlag(1414)
  UnloadMesData()
  ClearTalkInfo()
  UnloadUnit(local3.SOGUARD)
  UnloadUnit(local3.DAN)
  DispExtraCharacter(true)
  ChangeCameraDist(local3.camera)
  WaitCameraDist()
  CharCameraMode(0)
  ChangeMap(39, 0, 0)
  SetUnitPos(0, local3.x - 0.3, local3.y, local3.z + 0.3)
  Fadein(true, true, 60)
  WaitFade()
end
