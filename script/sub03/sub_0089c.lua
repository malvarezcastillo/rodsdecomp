Fadeout(true, true, 0, 60)
WaitFade()
do
  local local1 = 0
  local local2 = 0
  DeleteAllEnemy()
  local local3 = {}
  local local4, local5, local6

  local function PlacePartyNearHero() -- lines 1015-1077
    Pass()
    local3.PT1 = GetChrType(1)
    local3.PT2 = GetChrType(2)
    local3.x, local3.y, local3.z = GetUnitPos(0)
    local3.dir = GetUnitDir(0)
    if local3.dir == 6 then
      local3.dir = 1
    end
    if local3.dir == 4 then
      local3.dir = 2
    end
    if local3.dir == 7 then
      local3.dir = 0
    end
    if local3.dir == 5 then
      local3.dir = 0
    end
    if local3.PT1 ~= -1 then
      local3.P1t = {
        0.2,
        -0.3,
        -0.2,
        -0.3,
        -0.2,
        0.3,
        0.2,
        0.3
      }
      SetUnitPos(1, local3.x + local3.P1t[local3.dir * 2 + 1], local3.y, local3.z + local3.P1t[local3.dir * 2 + 2])
      SetUnitDir(1, local3.dir)
    end
    if local3.PT2 ~= -1 then
      local3.P2t = {
        0.4,
        -0.15,
        -0.4,
        -0.15,
        -0.4,
        0.15,
        0.4,
        0.15
      }
      SetUnitPos(2, local3.x + local3.P2t[local3.dir * 2 + 1], local3.y, local3.z + local3.P2t[local3.dir * 2 + 2])
      SetUnitDir(2, local3.dir)
    end
  end

  local function MoveCameraToUnit(unit, duration) -- lines 1081-1085
    local3.a1, local3.b1, local3.c1 = GetUnitPos(unit)
    MoveCamera(duration, local3.a1, local3.b1, local3.c1 + -0.25)
  end

  local function MoveCameraBetween(unit1, unit2, duration) -- lines 1089-1101
    local3.a, local3.b, local3.c = GetUnitPos(unit1)
    local3.aa, local3.bb, local3.cc = GetUnitPos(unit2)
    local3.ra = (local3.a + local3.aa) / 2
    local3.rb = (local3.b + local3.bb) / 2
    local3.rc = (local3.c + local3.cc) / 2
    MoveCamera(duration, local3.ra, local3.rb, local3.rc + -0.25)
  end

  local function TurnToUnit(unit, target) -- lines 1105-1135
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

  OnGameFlag(4000)
  DispExtraCharacter(false)
  HideParty(1, true)
  HideParty(2, true)
  local3.NINA = LoadUnit(21, 93)
  local3.ENM = LoadUnit(19, 53)
  local3.ENM2 = LoadUnit(19, 53)
  local3.ENM3 = LoadUnit(19, 53)
  local3.ENM4 = LoadUnit(19, 53)
  local3.x, local3.y, local3.z = -10.662, 0.507812, 10.345
  SetUnitPos(local3.NINA, local3.x, local3.y, local3.z)
  SetUnitPos(local3.ENM, local3.x + 0.6, local3.y, local3.z - 0.6)
  SetUnitPos(local3.ENM2, local3.x + 0.4, local3.y, local3.z - 0.6)
  SetUnitPos(local3.ENM3, local3.x + 0.4, local3.y, local3.z - 0.4)
  SetUnitPos(local3.ENM4, local3.x + 0.6, local3.y, local3.z - 0.4)
  SetUnitPos(0, local3.x + 0.3, local3.y, local3.z - 0.1)
  TurnToUnit(0, local3.ENM)
  TurnToUnit(local3.NINA, 0)
  TurnToUnit(local3.ENM, local3.NINA)
  SetUnitDir(local3.ENM2, 3)
  SetUnitDir(local3.ENM3, 0)
  SetUnitDir(local3.ENM4, 1)
  SetUnitMotion(0, 2)
  SetUnitFixMotionFlag(0, false)
  SetUnitMotion(local3.ENM2, 8)
  SetUnitMotion(local3.ENM3, 8)
  SetUnitMotion(local3.ENM4, 8)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("ニーナ ", "Nina　", "Nina　", local3.NINA)
  RegistTalkInfoL("チンピラ ", "Hoodlum　", "Hoodlum　", local3.ENM)
  local3.camera = GetCameraDist()
  EventCameraMode()
  ChangeCameraDist(130, 1)
  MoveCameraBetween(local3.ENM, local3.NINA, 1)
  LoadMesData("s0089c.msg")
  Fadein(true, false, 60)
  WaitFade()
  SetMes(0)
  WaitTime(0.5)
  SetMes(1)
  WaitTime(0.5)
  SetMes(2)
  WaitTime(0.5)
  SetBgmVolume(0, 120)
  MoveUnit(local3.ENM, 1, 0, 0, true)
  WaitMoveUnit(local3.ENM)
  SetUnitAlpha(local3.ENM2, 0, 1)
  SetUnitAlpha(local3.ENM3, 0, 1)
  SetUnitAlpha(local3.ENM4, 0, 1)
  WaitUnitAlpha(local3.ENM4)
  SetUnitDisp(local3.ENM2, false)
  SetUnitDisp(local3.ENM3, false)
  SetUnitDisp(local3.ENM4, false)
  MoveCameraBetween(0, local3.NINA, 20)
  WaitMoveCamera()
  PlayBgm(6)
  SetFieldBgmNo(6)
  MoveUnit(0, local3.x + 0.2, local3.y, local3.z + 0.1)
  WaitMoveUnit(0)
  TurnToUnit(0, local3.NINA)
  TurnToUnit(local3.NINA, 0)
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
  SetMes(10)
  WaitTime(0.5)
  SetMes(11)
  WaitTime(0.5)
  SetMes(12)
  WaitTime(0.5)
  SetMes(13)
  WaitTime(0.5)
  SetMes(14)
  WaitTime(0.5)
  SetMes(15)
  WaitTime(0.5)
  SetMes(16)
  WaitTime(0.5)
  SetBranch(0)
  SetMes(17)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    if 0 >= GetInviteLimitNum() then
      SetMes(23)
      WaitTime(0.5)
      SetMes(24)
      WaitTime(0.5)
      OnGameFlag(1880)
    else
      SetMes(25)
      WaitTime(0.5)
      SetMes(26)
      WaitTime(0.5)
      SetBgmVolume(0, 30)
      WaitFrame(30)
      PlaySe(45)
      SetMesAsync(27)
      WaitTime(3.6)
      SetBgmVolume(127, 30)
      WaitMes()
      WaitTime(0.5)
      SetMes(28)
      WaitTime(0.5)
      OnGameFlag(1880)
      OnGameFlag(1881)
      local1 = GuildPartyIn(25)
      local2 = 1
    end
  else
    SetMes(18)
    WaitTime(0.5)
    StartAutoEmotion(local3.NINA, 19, 1)
    PlaySe(52)
    WaitTime(1)
    SetMes(19)
    WaitTime(0.5)
    SetMes(20)
    WaitTime(0.5)
    SetMes(21)
    WaitTime(0.5)
    MoveUnit(local3.NINA, -8.946, local3.y, 9.67)
    WaitMoveUnit(local3.NINA)
    TurnToUnit(0, local3.NINA)
    SetMes(22)
    WaitTime(0.5)
    OnGameFlag(1880)
  end
  Fadeout(true, false, 0, 60)
  WaitFade()
  UnloadUnit(local3.NINA)
  UnloadUnit(local3.ENM)
  UnloadUnit(local3.ENM2)
  UnloadUnit(local3.ENM3)
  UnloadUnit(local3.ENM4)
  UnloadMesData()
  ClearTalkInfo()
  DispExtraCharacter(true)
  SetQuestID(-1)
  SetQuestTown(-1)
  OffGameFlag(4004)
  OffGameFlag(4006)
  OffGameFlag(4007)
  OffGameFlag(4000)
  HideParty(1, false)
  HideParty(2, false)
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
  PlacePartyNearHero()
  ChangeCameraDist(local3.camera, 1)
  WaitCameraDist()
  CharCameraMode(0)
  Fadein(true, true, 60)
  WaitFade()
end
