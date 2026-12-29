Fadeout(true, true, 0, 60)
WaitFade()
MoveUnit(0, 0, 0, 0, true)
WaitMoveUnit(0)
DeleteAllEnemy()
do
  local local1 = {}

  local function PlacePartyNearHero() -- lines 1005-1067
    Pass()
    local1.PT1 = GetChrType(1)
    local1.PT2 = GetChrType(2)
    local1.x, local1.y, local1.z = GetUnitPos(0)
    local1.dir = GetUnitDir(0)
    if local1.dir == 6 then
      local1.dir = 1
    end
    if local1.dir == 4 then
      local1.dir = 2
    end
    if local1.dir == 7 then
      local1.dir = 0
    end
    if local1.dir == 5 then
      local1.dir = 0
    end
    if local1.PT1 ~= -1 then
      local1.P1t = {
        0.2,
        -0.3,
        -0.2,
        -0.3,
        -0.2,
        0.3,
        0.2,
        0.3
      }
      SetUnitPos(1, local1.x + local1.P1t[local1.dir * 2 + 1], local1.y, local1.z + local1.P1t[local1.dir * 2 + 2])
      SetUnitDir(1, local1.dir)
    end
    if local1.PT2 ~= -1 then
      local1.P2t = {
        0.4,
        -0.15,
        -0.4,
        -0.15,
        -0.4,
        0.15,
        0.4,
        0.15
      }
      SetUnitPos(2, local1.x + local1.P2t[local1.dir * 2 + 1], local1.y, local1.z + local1.P2t[local1.dir * 2 + 2])
      SetUnitDir(2, local1.dir)
    end
  end

  local function GetMidpoint(unit1, unit2) -- lines 1071-1083
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    return local1.ra, local1.rb, local1.rc
  end

  local function JumpUnit(unit, height) -- lines 1087-1109
    local1.t = {
      0.1,
      0.09,
      0.08,
      0.07,
      0.06,
      0.05,
      0.04,
      0.03,
      0.02,
      0.01,
      0,
      -0.01,
      -0.02,
      -0.03,
      -0.04,
      -0.05,
      -0.06,
      -0.07,
      -0.08,
      -0.09,
      -0.1
    }
    local1.cnt = 1
    local1.py = 0
    local1.jx, local1.jy, local1.jz = GetUnitOffset(unit)
    while local1.cnt < 22 do
      local1.py = local1.py + local1.t[local1.cnt] * 0.5 * height
      SetUnitOffset(unit, local1.jx, local1.jy + local1.py, local1.jz)
      local1.cnt = local1.cnt + 1
      WaitFrame(1)
    end
  end

  local function TurnToUnit(unit, target) -- lines 1111-1141
    local1.x1, local1.y1, local1.z1 = GetUnitPos(unit)
    local1.x2, local1.y2, local1.z2 = GetUnitPos(target)
    if local1.z1 <= local1.z2 then
      if local1.x1 <= local1.x2 then
        SetUnitDir(unit, 1)
      else
        SetUnitDir(unit, 0)
      end
    elseif local1.x1 <= local1.x2 then
      SetUnitDir(unit, 2)
    else
      SetUnitDir(unit, 3)
    end
  end

  local local6, local7, local8
  DispExtraCharacter(false)
  local1.HIROINE = LoadUnit(1, 19)
  local1.VISERUK = LoadUnit(3, 5)
  SetEventMoveSpeedRate(0, 0.5)
  SetEventMoveSpeedRate(local1.HIROINE, 0.5)
  SetEventMoveSpeedRate(local1.VISERUK, 0.5)
  SetUnitPos(0, 0, 0.0078, 3.15)
  SetUnitPos(local1.HIROINE, -0.1, 0.0078, 3.35)
  SetUnitPos(local1.VISERUK, 0.1, 0.0078, 3.35)
  RegistTalkInfoL("<HEROINE>", "<HEROINE>", "<HEROINE>", local1.HIROINE)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("ヴィセルク ", "Viselc　", "Viselc　", local1.VISERUK)
  HideParty(1, true)
  HideParty(2, true)
  local1.camera = GetCameraDist()
  ChangeCameraDist(130, 1)
  WaitCameraDist()
  EventCameraMode()
  local6, local7, local8 = GetUnitPos(0)
  SetCameraPos(local6, local7, local8 + -0.25)
  LoadMesData("s0059.msg")
  local1.BOSSa = LoadUnit(19, 36)
  local1.BOSSb = LoadUnit(19, 36)
  local1.BOSSc = LoadUnit(19, 36)
  local1.BOSSd = LoadUnit(19, 36)
  SetUnitPos(local1.BOSSa, 0, 0.0078, 0)
  SetUnitPos(local1.BOSSb, -0.7, 0.0078, 0.7)
  SetUnitPos(local1.BOSSc, 0.7, 0.0078, 0.7)
  SetUnitPos(local1.BOSSd, -0.5, 0.0078, -0.7)
  RegistEnemyAnnihilationScript("/script/sub02/sub_0059e.lbn")
  OnGameFlag(4004)
  OnGameFlag(4000)
  OnGameFlag(4006)
  OnGameFlag(4007)
  Fadein(true, false, 60)
  MoveUnit(0, 0, 0, -1.5, true)
  MoveUnit(local1.HIROINE, -0.2, 0, -1.5, true)
  MoveUnit(local1.VISERUK, 0.2, 0, -1.5, true)
  MoveCamera(100, 0, 0, -1.4, true)
  WaitFade()
  WaitMoveUnit(VISERUK)
  WaitTime(1)
  MoveCamera(60, 0, 0, -2, true)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(42)
  WaitTime(0.5)
  SetMes(43)
  WaitTime(0.5)
  MoveCamera(60, 0, 0, 2, true)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(44)
  WaitTime(0.5)
  SetUnitMotion(0, 2)
  SetUnitFixMotionFlag(0, false)
  SetUnitMotion(local1.HIROINE, 2)
  SetUnitFixMotionFlag(local1.HIROINE, false)
  SetUnitMotion(local1.VISERUK, 2)
  SetUnitFixMotionFlag(local1.VISERUK, false)
  SetBgmVolume(0, 120)
  WaitTime(0.5)
  Fadeout(true, true, 0, 60)
  WaitFade()
  UnloadUnit(local1.HIROINE)
  UnloadUnit(local1.VISERUK)
  UnloadMesData()
  ClearTalkInfo()
  CharCameraMode(0)
  DispExtraCharacter(true)
  HideParty(1, false)
  HideParty(2, false)
  PlacePartyNearHero()
  local1.BOSSe = LoadUnit(19, 36)
  SetUnitPos(local1.BOSSe, 0.5, 0.0078, -0.7)
  ChangeCameraDist(local1.camera)
  WaitCameraDist()
  PlayBgm(27)
  SetFieldBgmNo(27)
  Fadein(true, true, 60)
  WaitFade()
  OffGameFlag(4000)
end
