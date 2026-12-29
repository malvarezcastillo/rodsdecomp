Fadeout(false, true, 0, 60)
WaitFade()
do
  local local1 = {}
  local1.x, local1.y, local1.z = 0

  local function PlacePartyNearHero() -- lines 1007-1069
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

  local function MoveCameraToUnit(unit, duration) -- lines 1081-1085
    local1.a1, local1.b1, local1.c1 = GetUnitPos(unit)
    MoveCamera(duration, local1.a1, local1.b1, local1.c1 + -0.25)
  end

  local function MoveCameraBetween(unit1, unit2, duration) -- lines 1089-1101
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    MoveCamera(duration, local1.ra, local1.rb, local1.rc + -0.25)
  end

  local function SetCameraToUnit(unit) -- lines 1107-1113
    EventCameraMode()
    local1.a, local1.b, local1.c = GetUnitPos(unit)
    SetCameraPos(local1.a, local1.b, local1.c + -0.25)
  end

  HideParty(1, true)
  HideParty(2, true)
  OnGameFlag(4000)
  OnGameFlag(4001)
  local1.camera = GetCameraDist()
  ChangeMap(12, 1, 0)
  LoadMesData("d0223.msg")
  DispExtraCharacter(false)
  local1.HEROINE = LoadUnit(20, 66)
  local1.rusifi = LoadUnit(2, 1, 0)
  local1.x, local1.y, local1.z = 8.9, 0.0078, -4.5
  SetUnitPos(local1.HEROINE, local1.x - 0.2, local1.y, local1.z + 0.4)
  SetUnitPos(local1.rusifi, local1.x - 0.25 - 0.1, local1.y, local1.z - 0.3 + 0.5)
  SetUnitPos(0, local1.x + 0.2 - 0.3, local1.y, local1.z - 0.5 + 0.6)
  SetUnitDir(0, 3)
  SetUnitDir(local1.HEROINE, 3)
  SetUnitDir(local1.rusifi, 3)
  EventCameraMode()
  ChangeCameraDist(130, 1)
  SetCameraPos(local1.x - 0.025, local1.y, local1.z - 0.25 + -0.25)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("<HEROINE>", "<HEROINE>", "<HEROINE>", local1.HEROINE)
  RegistTalkInfoL("ルシフィ ", "Lucifi　", "Lucifi　", local1.rusifi)
  Fadein(true, false, 60)
  SetEventMoveSpeedRate(0, 1)
  SetEventMoveSpeedRate(local1.HEROINE, 0.6)
  SetEventMoveSpeedRate(local1.rusifi, 0.8)
  MoveUnit(local1.HEROINE, local1.x, local1.y, local1.z)
  MoveUnit(local1.rusifi, local1.x - 0.25, local1.y, local1.z - 0.3)
  MoveUnit(0, local1.x + 0.2, local1.y, local1.z - 0.5)
  WaitMoveUnit(local1.HEROINE)
  SetUnitDir(local1.HEROINE, 2)
  WaitMoveUnit(0)
  SetUnitDir(0, 2)
  WaitTime(0.5)
  SetMes(0)
  WaitTime(0.5)
  SetUnitDir(local1.rusifi, 3)
  MoveCameraToUnit(local1.rusifi, 10)
  WaitMoveCamera()
  WaitTime(0.2)
  StartEmotion(local1.rusifi, 0, 96, true)
  WaitTime(0.2)
  SetMes(1)
  WaitTime(0.5)
  EndEmotion(local1.rusifi)
  SetUnitDir(0, 3)
  SetUnitDir(local1.rusifi, 3)
  SetUnitDir(local1.HEROINE, 3)
  MoveCamera(30, -0.2, 0, -0.1, true)
  Fadeout(true, false, 0, 30)
  WaitFade()
  local1.x, local1.y, local1.z = 0.8, 0.0078, -10.5
  SetCameraPos(local1.x + 0.3, local1.y, local1.z + -0.25 + 0.3)
  local1.colm = LoadUnit(20, 54, 0)
  SetUnitPos(local1.colm, local1.x, local1.y, local1.z)
  SetUnitDir(local1.colm, 3)
  MoveCamera(30, local1.x + 0.1, local1.y, local1.z + -0.25 + 0.2)
  Fadein(true, false, 30)
  WaitFade()
  SetUnitDir(local1.colm, 0)
  WaitTime(0.5)
  SetUnitDir(local1.colm, 3)
  WaitTime(0.5)
  SetUnitDir(local1.colm, 2)
  WaitTime(0.5)
  SetUnitDir(local1.colm, 3)
  WaitTime(0.5)
  WaitTime(0.5)
  SetEventMoveSpeedRate(local1.colm, 0.5)
  MoveUnit(local1.colm, -2, 0, -0.5, true)
  WaitTime(0.5)
  WaitTime(0.5)
  WaitTime(0.5)
  WaitTime(0.5)
  WaitTime(0.5)
  Fadeout(true, false, 0, 30)
  WaitFade()
  local1.x, local1.y, local1.z = GetUnitPos(local1.rusifi)
  SetCameraPos(local1.x - 0.3, local1.y, local1.z + -0.25 - 0.2 - 0.2)
  SetUnitDir(0, 3)
  SetUnitDir(local1.rusifi, 3)
  SetUnitDir(local1.HEROINE, 3)
  MoveCamera(30, local1.x, local1.y, local1.z + -0.25 - 0.2)
  Fadein(true, false, 30)
  WaitFade()
  WaitTime(0.5)
  SetMes(2)
  WaitTime(0.5)
  WaitTime(0.5)
  Fadeout(true, false, 0, 60)
  WaitFade()
  UnloadMesData()
  PartyIn(0, 0)
  CharCameraMode(0)
  ChangeCameraDist(local1.camera, 1)
  WaitCameraDist()
  OnGameFlag(72)
  HideParty(1, false)
  HideParty(2, false)
  UnloadUnit(local1.HEROINE)
  UnloadUnit(local1.rusifi)
  UnloadUnit(local1.colm)
  local1.x, local1.y, local1.z = GetUnitPos(0)
  ChangeMap(12, 1, 0)
  DispExtraCharacter(true)
  SetUnitPos(0, local1.x, local1.y, local1.z)
  SetUnitDir(0, 3)
  PlacePartyNearHero()
  Fadein(true, true, 60)
  WaitFade()
  OffGameFlag(4000)
  OffGameFlag(4001)
end
