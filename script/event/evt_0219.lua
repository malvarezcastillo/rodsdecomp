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

  local function MoveCameraBetween3(unit1, unit2, unit3, duration) -- lines 1105-1259
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.aaa, local1.bbb, local1.ccc = GetUnitPos(unit3)
    if local1.a > local1.aa then
      if local1.a > local1.aaa then
        local1.ax1 = local1.a
      else
        local1.ax1 = local1.aaa
      end
    elseif local1.aaa > local1.aa then
      local1.ax1 = local1.aaa
    else
      local1.ax1 = local1.aa
    end
    if local1.a < local1.aa then
      if local1.a < local1.aaa then
        local1.ax2 = local1.a
      else
        local1.ax2 = local1.aaa
      end
    elseif local1.aaa < local1.aa then
      local1.ax2 = local1.aaa
    else
      local1.ax2 = local1.aa
    end
    if local1.b > local1.bb then
      if local1.b > local1.bbb then
        local1.by1 = local1.b
      else
        local1.by1 = local1.bbb
      end
    elseif local1.bbb > local1.bb then
      local1.by1 = local1.bbb
    else
      local1.by1 = local1.bb
    end
    if local1.b < local1.bb then
      if local1.b < local1.bbb then
        local1.by2 = local1.b
      else
        local1.by2 = local1.bbb
      end
    elseif local1.bbb < local1.bb then
      local1.by2 = local1.bbb
    else
      local1.by2 = local1.bb
    end
    if local1.c > local1.cc then
      if local1.c > local1.ccc then
        local1.cz1 = local1.c
      else
        local1.cz1 = local1.ccc
      end
    elseif local1.ccc > local1.cc then
      local1.cz1 = local1.ccc
    else
      local1.cz1 = local1.cc
    end
    if local1.c < local1.cc then
      if local1.c < local1.ccc then
        local1.cz2 = local1.c
      else
        local1.cz2 = local1.ccc
      end
    elseif local1.ccc < local1.cc then
      local1.cz2 = local1.ccc
    else
      local1.cz2 = local1.cc
    end
    local1.a = (local1.ax1 + local1.ax2) / 2
    local1.b = (local1.by1 + local1.by2) / 2
    local1.c = (local1.cz1 + local1.cz2) / 2
    MoveCamera(duration, local1.a, local1.b, local1.c + -0.25)
  end

  local function SetCameraToUnit(unit) -- lines 1265-1271
    EventCameraMode()
    local1.a, local1.b, local1.c = GetUnitPos(unit)
    SetCameraPos(local1.a, local1.b, local1.c + -0.25)
  end

  HideParty(1, true)
  HideParty(2, true)
  OnGameFlag(4000)
  OnGameFlag(4001)
  local1.camera = GetCameraDist()
  ChangeMap(12, 3, 0)
  DeleteAllEnemy()
  LoadMesData("d0219.msg")
  DispExtraCharacter(false)
  local1.HEROINE = LoadUnit(20, 66)
  local1.rusifi = LoadUnit(2, 1, 0)
  local1.x, local1.y, local1.z = 9.4, 0.0078, 8.5
  SetUnitPos(0, local1.x, local1.y, local1.z)
  SetUnitPos(local1.HEROINE, local1.x - 0.2, local1.y, local1.z + 0.2)
  SetUnitPos(local1.rusifi, local1.x + 0.2, local1.y, local1.z + 0.5)
  local1.x, local1.y, local1.z = GetUnitPos(0)
  SetCameraPos(local1.x, local1.y, local1.z + -0.25)
  SetUnitDir(0, 3)
  SetUnitDir(local1.HEROINE, 3)
  SetUnitDir(local1.rusifi, 3)
  EventCameraMode()
  ChangeCameraDist(200, 1)
  SetCameraPos(3.3, 0.0078, 3.1)
  MoveCamera(390, 6.3, 0.0078, 4.8)
  Fadein(true, false, 60)
  WaitFade()
  Set2DEffect(true, 1)
  WaitFrame(240)
  Set2DEffect(true, 4)
  WaitFrame(60)
  Fadeout(true, false, 0, 30)
  WaitFade()
  ChangeCameraDist(130, 1)
  MoveCameraBetween(0, local1.HEROINE, 1)
  WaitMoveCamera()
  WaitTime(0.5)
  Fadein(true, false, 30)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("<HEROINE>", "<HEROINE>", "<HEROINE>", local1.HEROINE)
  RegistTalkInfoL("ルシフィ ", "Lucifi　", "Lucifi　", local1.rusifi)
  SetEventMoveSpeedRate(0, 0.5)
  SetEventMoveSpeedRate(local1.HEROINE, 0.4)
  SetEventMoveSpeedRate(local1.rusifi, 0.5)
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(0)
  WaitTime(0.5)
  SetMes(1)
  WaitTime(0.5)
  MoveCameraBetween3(0, local1.rusifi, local1.HEROINE, 30)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(2)
  WaitTime(0.5)
  SetUnitDir(local1.HEROINE, 1)
  SetUnitDir(0, 1)
  SetMes(3)
  WaitTime(0.5)
  WaitTime(0.5)
  StartEmotion(local1.rusifi, 10)
  MoveCameraToUnit(local1.rusifi, 60)
  WaitMoveCamera()
  WaitTime(0.5)
  EndEmotion(local1.rusifi)
  WaitTime(0.5)
  SetMes(4)
  WaitTime(0.5)
  MoveCameraBetween3(0, local1.rusifi, local1.HEROINE, 20)
  WaitMoveCamera()
  WaitTime(0.2)
  StartEmotion(0, 1)
  PlaySe(54)
  WaitTime(0.5)
  SetMes(5)
  WaitTime(0.5)
  EndEmotion(0)
  WaitTime(0.5)
  SetMes(6)
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(7)
  WaitTime(0.5)
  MoveCameraToUnit(local1.rusifi, 30)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(8)
  WaitTime(0.5)
  MoveCameraToUnit(0, 10)
  StartEmotion(0, 0, 96, true)
  WaitTime(0.5)
  SetMes(9)
  WaitTime(0.5)
  EndEmotion(0)
  MoveCameraBetween3(0, local1.rusifi, local1.HEROINE, 60)
  SetMes(10)
  WaitTime(0.5)
  StartEmotion(0, 15)
  WaitTime(0.5)
  SetMes(11)
  WaitTime(0.5)
  EndEmotion(0)
  SetMes(12)
  WaitTime(0.5)
  SetUnitMotion(local1.HEROINE, 6)
  SetMes(13)
  WaitTime(0.5)
  SetUnitDir(0, 5)
  SetUnitDir(local1.HEROINE, 2)
  MoveCameraToUnit(0, 20)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(14)
  WaitTime(0.5)
  WaitTime(0.5)
  SetEventMoveSpeedRate(0, 0.6)
  SetEventMoveSpeedRate(local1.HEROINE, 0.5)
  SetEventMoveSpeedRate(local1.rusifi, 0.6)
  CharCameraMode(0)
  local1.x, local1.y, local1.z = -0.2, 0, -1.2
  MoveUnit(0, local1.x - 0.1, local1.y, local1.z, true)
  WaitTime(0.4)
  MoveUnit(local1.rusifi, local1.x, local1.y, local1.z - 0.2, true)
  WaitTime(0.2)
  SetUnitFixMotionFlag(local1.HEROINE, false)
  MoveUnit(local1.HEROINE, local1.x, local1.y, local1.z + 0.2, true)
  WaitMoveUnit(0)
  SetUnitDir(0, 3)
  SetCameraToUnit(0)
  StartEmotion(0, 0, 96, true)
  WaitTime(0.5)
  WaitTime(0.5)
  EndEmotion(0)
  MoveCamera(30, -0.2, 0, -0.4, true)
  Fadeout(true, false, 0, 30)
  WaitFade()
  local1.x, local1.y, local1.z = 4.75, 0.0078, 0.7
  SetCameraPos(local1.x + 0.2, local1.y, local1.z + -0.25 + 0.4)
  local1.colm = LoadUnit(20, 54, 0)
  SetUnitPos(local1.colm, local1.x, local1.y, local1.z)
  SetUnitDir(local1.colm, 3)
  MoveCamera(30, local1.x + 0.1, local1.y, local1.z + -0.25 + 0.2)
  Fadein(true, false, 30)
  WaitFade()
  WaitTime(0.5)
  WaitTime(0.5)
  SetUnitDir(local1.colm, 2)
  WaitTime(0.5)
  SetUnitDir(local1.colm, 3)
  WaitTime(0.5)
  WaitTime(0.5)
  SetEventMoveSpeedRate(local1.colm, 0.5)
  MoveUnit(local1.colm, -0.5, 0, -2, true)
  WaitTime(0.5)
  WaitTime(0.5)
  WaitTime(0.5)
  WaitTime(0.5)
  WaitTime(0.5)
  Fadeout(true, false, 0, 30)
  WaitFade()
  local1.x, local1.y, local1.z = GetUnitPos(0)
  SetCameraPos(local1.x - 0.1, local1.y, local1.z + -0.25 - 0.2)
  MoveCameraToUnit(0, 30)
  Fadein(true, false, 30)
  WaitFade()
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(15)
  WaitTime(0.5)
  SetMes(16)
  WaitTime(0.5)
  SetUnitDir(0, 1)
  SetUnitDir(local1.rusifi, 3)
  SetUnitDir(local1.HEROINE, 2)
  MoveCameraBetween3(0, local1.rusifi, local1.HEROINE, 20)
  WaitMoveCamera()
  WaitTime(0.3)
  SetMes(17)
  WaitTime(0.5)
  SetUnitMotion(local1.HEROINE, 6)
  SetUnitFixMotionFlag(local1.HEROINE, false)
  SetMes(18)
  WaitTime(0.5)
  WaitTime(0.5)
  Fadeout(true, false, 0, 60)
  WaitFade()
  UnloadMesData()
  PartyIn(0, 0)
  CharCameraMode(0)
  ChangeCameraDist(local1.camera, 1)
  WaitCameraDist()
  OnGameFlag(35)
  OnGameFlag(71)
  HideParty(1, false)
  HideParty(2, false)
  UnloadUnit(local1.HEROINE)
  UnloadUnit(local1.rusifi)
  UnloadUnit(local1.colm)
  local1.x, local1.y, local1.z = GetUnitPos(0)
  ChangeMap(12, 3, 0)
  DispExtraCharacter(true)
  SetUnitPos(0, local1.x, local1.y, local1.z)
  SetUnitDir(0, 3)
  PlacePartyNearHero()
  Fadein(true, true, 60)
  WaitFade()
  OffGameFlag(4000)
  OffGameFlag(4001)
end
