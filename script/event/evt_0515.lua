Fadeout(false, true, 0, 30)
WaitFade()
do
  local local1 = {}

  local function PlacePartyNearHero() -- lines 1005-1061
    Pass()
    local1.PT1 = GetChrType(1)
    local1.PT2 = GetChrType(2)
    local1.x, local1.y, local1.z = GetUnitPos(0)
    local1.dir = GetUnitDir(0)
    if local1.dir == 6 then
      local1.dir = 1
    elseif local1.dir == 4 then
      local1.dir = 2
    elseif local1.dir == 7 then
      local1.dir = 0
    elseif local1.dir == 5 then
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

  local function MoveCameraToUnit(unit, duration) -- lines 1067-1071
    local1.a, local1.b, local1.c = GetUnitPos(unit)
    MoveCamera(duration, local1.a, local1.b, local1.c + -0.25)
  end

  local function MoveCameraBetween(unit1, unit2, duration) -- lines 1075-1087
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.a = (local1.a + local1.aa) / 2
    local1.b = (local1.b + local1.bb) / 2
    local1.c = (local1.c + local1.cc) / 2
    MoveCamera(duration, local1.a, local1.b, local1.c + -0.25)
  end

  OnGameFlag(4001)
  ChangeMap(28, 10, 0)
  HideParty(1, true)
  HideParty(2, true)
  OnGameFlag(4001)
  local1.camera = GetCameraDist()
  ChangeCameraDist(130, 1)
  WaitCameraDist()
  DeleteAllEnemy()
  LoadMesData("d0515.msg")
  local1.HEROINE = LoadUnit(20, 66)
  local1.LICIRU = LoadUnit(4, 19)
  SetEventMoveSpeedRate(0, 1)
  local1.x, local1.y, local1.z = 16, 0.0078, 9.7
  SetUnitPos(0, local1.x - 0, local1.y, local1.z + 0)
  SetUnitPos(local1.HEROINE, local1.x + 0.2, local1.y, local1.z + 0.15)
  SetUnitPos(local1.LICIRU, local1.x - 0.2, local1.y, local1.z + 0.15)
  SetUnitDir(0, 5)
  SetUnitDir(local1.HEROINE, 0)
  SetUnitDir(local1.LICIRU, 1)
  RegistTalkInfoL("<HEROINE>", "<HEROINE>", "<HEROINE>", local1.HEROINE)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("リーシル ", "Lisir　", "Lisir　", local1.LICIRU)
  EventCameraMode()
  SetCameraPos(local1.x, local1.y, local1.z + -0.25 + 0.3)
  Fadein(true, false, 30)
  WaitFade()
  SetMes(0)
  WaitTime(0.5)
  SetMes(1)
  WaitTime(0.5)
  SetUnitDir(local1.HEROINE, 3)
  SetUnitDir(local1.LICIRU, 2)
  MoveCamera(30, 0, 0, -0.15, true)
  SetMes(2)
  WaitTime(0.5)
  SetMes(3)
  WaitTime(0.5)
  WaitTime(0.2)
  SetEventMoveSpeedRate(local1.HEROINE, 0.6)
  SetEventMoveSpeedRate(0, 0.6)
  SetEventMoveSpeedRate(local1.LICIRU, 0.6)
  MoveUnit(0, 0, 0, -1.5, true)
  WaitTime(0.3)
  MoveUnit(local1.LICIRU, 0.1, 0, -1.5, true)
  WaitTime(0.3)
  MoveUnit(local1.HEROINE, -0.1, 0, -1.5, true)
  Fadeout(true, false, 0, 30)
  WaitFade()
  UnloadUnit(local1.HEROINE)
  UnloadUnit(local1.LICIRU)
  HideParty(1, false)
  HideParty(2, false)
  UnloadMesData()
  OffGameFlag(4000)
  PartyIn(0, 0)
  ChangeMap(28, 7, 0)
  SetUnitPos(0, 15.5, 0.0078, 8.3)
  SetUnitDir(0, 4)
  PlacePartyNearHero()
  CharCameraMode(0)
  ChangeCameraDist(local1.camera, 1)
  WaitCameraDist()
  Fadein(true, true, 30)
  WaitFade()
  OffGameFlag(4001)
end
