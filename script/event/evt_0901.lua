OnGameFlag(4015)
DeleteAllEnemy()
do
  local local1 = {}

  local function MoveCameraToUnit(unit, duration) -- lines 1001-1005
    local1.a1, local1.b1, local1.c1 = GetUnitPos(unit)
    MoveCamera(duration, local1.a1, local1.b1, local1.c1 + -0.25)
  end

  local function MoveCameraBetween(unit1, unit2, duration) -- lines 1009-1021
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    MoveCamera(duration, local1.ra, local1.rb, local1.rc + -0.25)
  end

  local function PlacePartyNearHero() -- lines 1027-1089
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

  local1.camera = GetCameraDist()
  HideParty(1, true)
  HideParty(2, true)
  ChangeCameraDist(130, 1)
  OnGameFlag(4001)
  OnGameFlag(4000)
  LoadMesData("d0901.msg")
  local1.rusifi = LoadUnit(2, 1, 0)
  local1.LICIRU = LoadUnit(4, 19, 0)
  SetUnitPos(0, -0.15000000000000002, 0.0078, 8.8)
  SetUnitPos(local1.rusifi, 0, 0.0078, 9)
  SetUnitPos(local1.LICIRU, 0.15000000000000002, 0.0078, 9)
  SetUnitDir(0, 3)
  SetUnitDir(local1.rusifi, 2)
  SetUnitDir(local1.LICIRU, 2)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("リーシル ", "Lisir　", "Lisir　", local1.LICIRU)
  RegistTalkInfoL("ルシフィ ", "Lucifi　", "Lucifi　", local1.rusifi)
  EventCameraMode()
  SetCameraPos(0, 0.0078, 4.5)
  SetEventMoveSpeedRate(0, 0.5)
  SetEventMoveSpeedRate(local1.rusifi, 0.8)
  SetEventMoveSpeedRate(local1.LICIRU, 0.5)
  MoveCamera(420, 0, 0.0078, 8.5)
  Fadein(true, false, 60)
  WaitFade()
  Set2DEffect(true, 1)
  WaitFrame(200)
  MoveUnit(0, -0.2, 0.0078, 8.5)
  WaitFrame(20)
  MoveUnit(local1.LICIRU, 0.2, 0.0078, 8.7)
  WaitFrame(20)
  Set2DEffect(true, 4)
  WaitMoveCamera()
  WaitTime(0.5)
  WaitTime(0.5)
  WaitTime(0.5)
  MoveCameraToUnit(local1.LICIRU, 30)
  WaitMoveCamera()
  WaitTime(0.5)
  WaitTime(0.5)
  SetMesAsync(0)
  SetUnitDir(local1.LICIRU, 3)
  WaitTime(0.6)
  SetUnitDir(local1.LICIRU, 2)
  WaitTime(0.6)
  SetUnitDir(local1.LICIRU, 3)
  WaitTime(0.6)
  SetUnitDir(local1.LICIRU, 2)
  WaitMes()
  WaitTime(0.5)
  WaitTime(0.5)
  Fadeout(true, false, 0, 30)
  WaitFade()
  ChangeCameraDist(150, 1)
  ChangeMap(30, 4, 0)
  DeleteAllEnemy()
  SetCameraPos(0, 0.0078, -0.30000000000000004)
  MoveCamera(280, 0, 0, -1.5, true)
  ClearTalkInfo()
  Fadein(true, false, 30)
  WaitFade()
  WaitTime(0.5)
  SetMes(7)
  WaitTime(0.5)
  WaitMoveCamera()
  WaitTime(0.5)
  Fadeout(true, false, 0, 30)
  WaitFade()
  ChangeCameraDist(130, 1)
  ChangeMap(30, 7, 0)
  SetCameraPos(0, 0.0078, 8.5)
  local1.rusifi = LoadUnit(2, 1, 0)
  local1.LICIRU = LoadUnit(4, 19, 0)
  SetUnitPos(0, -0.2, 0.0078, 8.5)
  SetUnitPos(local1.rusifi, 0, 0.0078, 9)
  SetUnitPos(local1.LICIRU, 0.2, 0.0078, 8.7)
  SetUnitDir(0, 3)
  SetUnitDir(local1.rusifi, 2)
  SetUnitDir(local1.LICIRU, 2)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("リーシル ", "Lisir　", "Lisir　", local1.LICIRU)
  RegistTalkInfoL("ルシフィ ", "Lucifi　", "Lucifi　", local1.rusifi)
  Fadein(true, false, 30)
  WaitFade()
  SetEventMoveSpeedRate(0, 1)
  SetEventMoveSpeedRate(local1.rusifi, 0.7)
  WaitTime(0.5)
  WaitTime(0.5)
  MoveCameraToUnit(0, 10)
  WaitMoveCamera()
  MoveUnit(0, -0.1, 0, -0.15, true)
  SetMesAsync(1)
  WaitMoveUnit(0)
  SetUnitMotion(0, 2)
  SetUnitFixMotionFlag(0, false)
  StartAutoEmotion(local1.LICIRU, 0, 1, 96, true)
  StartAutoEmotion(local1.rusifi, 0, 1)
  SetUnitDir(local1.LICIRU, 3)
  SetUnitDir(local1.rusifi, 3)
  WaitMes()
  WaitTime(0.5)
  MoveCameraBetween(local1.rusifi, 0, 30)
  MoveUnit(local1.rusifi, -0.1, 0, -0.15, true)
  SetMes(2)
  WaitTime(0.5)
  SetUnitDir(0, 1)
  WaitTime(0.5)
  WaitTime(0.5)
  SetUnitMotion(0, 1)
  SetUnitFixMotionFlag(0, false)
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(3)
  WaitTime(0.5)
  WaitTime(0.5)
  MoveCameraToUnit(0, 60)
  WaitTime(0.5)
  StartEmotion(0, 10)
  WaitTime(1.5)
  EndEmotion(0)
  WaitTime(0.5)
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(4)
  WaitTime(0.5)
  MoveCameraBetween(local1.LICIRU, local1.rusifi, 30)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(5)
  WaitTime(0.5)
  StartEmotion(local1.LICIRU, 2)
  SetMes(6)
  WaitTime(0.5)
  EndEmotion(local1.LICIRU)
  WaitTime(0.5)
  WaitTime(0.5)
  Fadeout(true, false, 0, 60)
  WaitFade()
  UnloadUnit(local1.rusifi)
  UnloadUnit(local1.LICIRU)
  HideParty(1, false)
  HideParty(2, false)
  PlacePartyNearHero()
  ClearTalkInfo()
  UnloadMesData()
  OnGameFlag(26)
  SetMainQuestID(80)
  CharCameraMode(0)
  ChangeCameraDist(local1.camera, 1)
  WaitFrame(1)
  Fadein(true, true, 60)
  WaitFade()
  OffGameFlag(4001)
  OffGameFlag(4000)
end
