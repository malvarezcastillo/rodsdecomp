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
  ChangeMap(12, 0, 0)
  LoadMesData("d0225.msg")
  DispExtraCharacter(false)
  local1.HEROINE = LoadUnit(20, 66)
  local1.rusifi = LoadUnit(2, 1, 0)
  local1.x, local1.y, local1.z = -7.5, 0.5078, -10
  SetUnitPos(0, local1.x + 0.8, local1.y, local1.z - 0.3)
  SetUnitPos(local1.HEROINE, local1.x + 0.2 + 0.9, local1.y, local1.z + 0.4 - 0.4)
  SetUnitPos(local1.rusifi, local1.x - 0.4 + 1, local1.y, local1.z + 0.15 - 0.5)
  SetUnitDir(0, 3)
  SetUnitDir(local1.HEROINE, 3)
  SetUnitDir(local1.rusifi, 3)
  EventCameraMode()
  ChangeCameraDist(130, 1)
  SetCameraPos(local1.x - 0.05, local1.y, local1.z + 0.2 + -0.25)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("<HEROINE>", "<HEROINE>", "<HEROINE>", local1.HEROINE)
  RegistTalkInfoL("ルシフィ ", "Lucifi　", "Lucifi　", local1.rusifi)
  Fadein(true, false, 60)
  SetEventMoveSpeedRate(0, 0.6)
  SetEventMoveSpeedRate(local1.HEROINE, 0.5)
  SetEventMoveSpeedRate(local1.rusifi, 0.7)
  MoveUnit(local1.rusifi, local1.x - 0.3, local1.y, local1.z + 0.2)
  WaitTime(0.3)
  MoveUnit(0, local1.x, local1.y, local1.z)
  MoveUnit(local1.HEROINE, local1.x + 0.2, local1.y, local1.z + 0.4)
  WaitMoveUnit(0)
  SetUnitDir(0, 3)
  WaitMoveUnit(local1.rusifi)
  SetUnitDir(local1.rusifi, 0)
  WaitMoveUnit(local1.HEROINE)
  SetUnitDir(local1.HEROINE, 0)
  SetUnitDir(0, 3)
  WaitTime(0.1)
  SetUnitDir(local1.rusifi, 0)
  WaitTime(0.1)
  SetUnitDir(local1.HEROINE, 0)
  WaitTime(0.4)
  SetUnitDir(0, 0)
  WaitTime(0.1)
  SetUnitDir(local1.rusifi, 3)
  WaitTime(0.1)
  SetUnitDir(local1.HEROINE, 1)
  WaitTime(0.4)
  SetUnitDir(0, 3)
  WaitTime(0.1)
  SetUnitDir(local1.rusifi, 0)
  WaitTime(0.1)
  SetUnitDir(local1.HEROINE, 0)
  WaitTime(0.4)
  SetMes(0)
  WaitTime(0.5)
  WaitTime(0.5)
  StartEmotion(local1.rusifi, 5)
  PlaySe(55)
  WaitTime(0.5)
  SetMes(1)
  WaitTime(0.5)
  EndEmotion(local1.rusifi)
  SetUnitDir(0, 0)
  WaitTime(0.5)
  SetMes(2)
  WaitTime(0.5)
  SetUnitDir(local1.HEROINE, 3)
  SetUnitDir(local1.rusifi, 2)
  SetMes(3)
  WaitTime(0.5)
  WaitTime(0.5)
  StartEmotion(0, 10)
  SetUnitDir(0, 5)
  SetUnitDir(local1.HEROINE, 0)
  SetUnitDir(local1.rusifi, 1)
  WaitTime(0.5)
  WaitTime(0.5)
  MoveCamera(30, 0, 0, 0.4, true)
  Fadeout(true, false, 0, 30)
  WaitFade()
  local1.x, local1.y, local1.z = -5.6, 0.0078, -1.1
  SetCameraPos(local1.x, local1.y, local1.z + -0.25 - 0.4)
  MoveCamera(60, local1.x, local1.y, local1.z + -0.25)
  EndEmotion(0)
  Fadein(true, false, 30)
  WaitFade()
  WaitMoveCamera()
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(4)
  WaitTime(0.5)
  Fadeout(true, false, 0, 30)
  WaitFade()
  MoveCameraBetween(local1.HEROINE, local1.rusifi, 1)
  WaitMoveCamera()
  local1.x, local1.y, local1.z = GetCameraPos()
  local1.z = local1.z + 0.2
  SetCameraPos(local1.x, local1.y, local1.z)
  MoveCameraBetween(local1.HEROINE, local1.rusifi, 30)
  Fadein(true, false, 30)
  WaitFade()
  WaitTime(0.5)
  SetMes(5)
  WaitTime(0.5)
  SetUnitMotion(local1.HEROINE, 6)
  SetUnitFixMotionFlag(local1.HEROINE, false)
  SetMes(6)
  WaitTime(0.5)
  WaitTime(0.5)
  Fadeout(true, false, 0, 60)
  WaitFade()
  UnloadMesData()
  PartyIn(0, 0)
  CharCameraMode(0)
  ChangeCameraDist(local1.camera, 1)
  WaitCameraDist()
  OnGameFlag(73)
  HideParty(1, false)
  HideParty(2, false)
  UnloadUnit(local1.HEROINE)
  UnloadUnit(local1.rusifi)
  local1.x, local1.y, local1.z = GetUnitPos(0)
  ChangeMap(12, 0, 0)
  DispExtraCharacter(true)
  SetUnitPos(0, local1.x, local1.y, local1.z)
  SetUnitDir(0, 3)
  PlacePartyNearHero()
  Fadein(true, true, 60)
  WaitFade()
  OffGameFlag(4000)
  OffGameFlag(4001)
end
