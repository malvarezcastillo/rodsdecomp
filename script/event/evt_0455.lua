OnGameFlag(4015)
DeleteAllEnemy()
OnGameFlag(4001)
OnGameFlag(4000)
do
  local local1 = {}

  local function MoveCameraToUnit(unit, duration) -- lines 1000-1002
    local1.a1, local1.b1, local1.c1 = GetUnitPos(unit)
    MoveCamera(duration, local1.a1, local1.b1, local1.c1 + -0.25)
  end

  local function MoveCameraBetween(unit1, unit2, duration) -- lines 1004-1010
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    MoveCamera(duration, local1.ra, local1.rb, local1.rc + -0.25)
  end

  local function SetCameraToUnit(unit) -- lines 1012-1015
    EventCameraMode()
    local1.a, local1.b, local1.c = GetUnitPos(unit)
    SetCameraPos(local1.a, local1.b, local1.c + -0.25)
  end

  local function PlacePartyNearHero() -- lines 1018-1049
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

  HideParty(1, true)
  HideParty(2, true)
  local1.camera = GetCameraDist()
  ChangeCameraDist(130, 1)
  WaitCameraDist()
  LoadMesData("d0455.msg")
  EventCameraMode()
  local1.HEROINE = LoadUnit(20, 66)
  local1.LICIRU = LoadUnit(4, 18, 0)
  SetUnitDir(0, 3)
  SetUnitDir(local1.HEROINE, 3)
  SetUnitDir(local1.LICIRU, 3)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("<HEROINE>", "<HEROINE>", "<HEROINE>", local1.HEROINE)
  RegistTalkInfoL("リーシル ", "Lisir　", "Lisir　", local1.LICIRU)
  local1.x, local1.y, local1.z = 10, 0.0078, 7.8
  SetCameraPos(10.73, local1.y, 8)
  MoveCamera(150, local1.x, local1.y, local1.z + -0.25)
  SetUnitDir(0, 3)
  SetUnitDir(local1.HEROINE, 3)
  SetUnitDir(local1.LICIRU, 3)
  SetUnitPos(0, local1.x + 0.4, local1.y, local1.z + 0.4)
  SetUnitPos(local1.HEROINE, local1.x + 0.2 + 0.3, local1.y, local1.z + 0.4 + 0.2)
  SetUnitPos(local1.LICIRU, local1.x + 0.4 + 0.2, local1.y, local1.z + 0.2 + 0.2)
  SetEventMoveSpeedRate(0, 0.4)
  SetEventMoveSpeedRate(local1.HEROINE, 0.4)
  SetEventMoveSpeedRate(local1.LICIRU, 0.4)
  MoveUnit(0, local1.x, local1.y, local1.z)
  MoveUnit(local1.HEROINE, local1.x + 0.2, local1.y, local1.z + 0.4)
  MoveUnit(local1.LICIRU, local1.x + 0.4, local1.y, local1.z + 0.2)
  Fadein(true, false, 60)
  WaitFade()
  WaitMoveCamera()
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(0)
  WaitTime(0.5)
  MoveCamera(45, 0.2, 0, 0.2, true)
  StartEmotion(local1.LICIRU, 5)
  PlaySe(55)
  SetMes(1)
  WaitTime(0.5)
  SetUnitDir(0, 1)
  WaitTime(0.5)
  SetMes(2)
  WaitTime(0.5)
  EndEmotion(local1.LICIRU)
  SetMes(3)
  WaitTime(0.5)
  SetUnitMotion(local1.HEROINE, 6)
  SetUnitFixMotionFlag(local1.HEROINE, false)
  SetMes(4)
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(5)
  WaitTime(0.5)
  SetMes(6)
  WaitTime(0.5)
  SetUnitMotion(local1.HEROINE, 6)
  SetUnitFixMotionFlag(local1.HEROINE, false)
  SetMes(7)
  WaitTime(0.5)
  SetEventMoveSpeedRate(0, 0.6)
  SetEventMoveSpeedRate(local1.HEROINE, 0.6)
  SetEventMoveSpeedRate(local1.LICIRU, 0.6)
  MoveUnit(0, -0.6, 0, -0.6, true)
  WaitTime(0.4)
  MoveUnit(local1.HEROINE, -1, 0, -1.1, true)
  WaitTime(0.2)
  MoveUnit(local1.LICIRU, -1.1, 0, -1, true)
  WaitTime(0.5)
  Fadeout(true, false, 0, 60)
  WaitFade()
  MoveUnit(0, 0, 0, 0, true)
  SetGameProgress(415)
  UnloadMesData()
  ClearTalkInfo()
  UnloadUnit(local1.HEROINE)
  UnloadUnit(local1.LICIRU)
  HideParty(1, false)
  HideParty(2, false)
  ChangeCameraDist(local1.camera, 1)
  WaitCameraDist()
  PartyIn(0, 0)
  CharCameraMode(0)
  SetUnitDir(0, 3)
  PlacePartyNearHero()
  Fadein(true, true, 60)
  WaitFade()
  OffGameFlag(4001)
  OffGameFlag(4000)
end
