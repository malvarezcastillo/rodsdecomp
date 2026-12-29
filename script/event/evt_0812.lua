do
  local local1 = {}
  local1.x, local1.y, local1.z = 0

  local function MoveCameraToUnit(unit, duration) -- lines 994-996
    local1.a1, local1.b1, local1.c1 = GetUnitPos(unit)
    MoveCamera(duration, local1.a1, local1.b1, local1.c1 + -0.25)
  end

  local function MoveCameraBetween3(unit1, unit2, unit3, duration) -- lines 999-1076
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
    local1.ra = (local1.ax1 + local1.ax2) / 2
    local1.rb = (local1.by1 + local1.by2) / 2
    local1.rc = (local1.cz1 + local1.cz2) / 2
    MoveCamera(duration, local1.ra, local1.rb, local1.rc + -0.25)
  end

  local function SetCameraToUnit(unit) -- lines 1078-1081
    EventCameraMode()
    local1.a, local1.b, local1.c = GetUnitPos(unit)
    SetCameraPos(local1.a, local1.b, local1.c + -0.25)
  end

  local function PlacePartyNearHero() -- lines 1083-1114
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

  SetWorkValue(0, GetCameraDist())
  DispExtraCharacter(false)
  HideParty(1, true)
  HideParty(2, true)
  ChangeCameraDist(180)
  DispExtraCharacter(false)
  OnGameFlag(4000)
  LoadMesData("d0812.msg")
  local1.VISERUK = LoadUnit(3, 5)
  local1.LICIRU = LoadUnit(4, 19)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("リーシル ", "Lisir　", "Lisir　", local1.LICIRU)
  RegistTalkInfoL("ヴィセルク ", "Viselc　", "Viselc　", local1.VISERUK)
  SetUnitPos(0, 0, 0.0078, -3)
  SetUnitPos(local1.VISERUK, 0, 0.0078, -3)
  SetUnitPos(local1.LICIRU, 0, 0.0078, -3)
  SetCameraToUnit(0)
  SetCameraPos(0, 0.0078, 1.4)
  WaitTime(0.5)
  Fadein(true, false, 60)
  WaitFade()
  WaitTime(1)
  MoveCamera(60, -1.75, 0.0078, -0.75)
  WaitMoveCamera()
  WaitTime(0.2)
  MoveCamera(30, -3.75, 0.0078, 1)
  WaitMoveCamera()
  WaitTime(0.2)
  MoveCamera(30, -1.75, 0.0078, 3)
  WaitMoveCamera()
  WaitTime(0.2)
  MoveCamera(80, 1.75, 0.0078, 3)
  WaitMoveCamera()
  WaitTime(0.2)
  MoveCamera(30, 3.75, 0.0078, 1)
  WaitMoveCamera()
  WaitTime(0.2)
  MoveCamera(30, 1.75, 0.0078, -0.75)
  WaitMoveCamera()
  WaitTime(0.2)
  MoveCamera(80, 0, 0.0078, -0.45)
  ChangeCameraDist(120, 80)
  WaitMoveCamera()
  WaitTime(0.2)
  SetUnitPos(0, 0, 0.0078, -1.3)
  MoveUnit(0, 0, 0, 1.1, true)
  WaitMoveUnit(0)
  WaitTime(0.5)
  MoveUnit(0, 0.2, 0, 0.1, true)
  WaitMoveUnit(0)
  WaitTime(0.3)
  SetUnitDir(0, 2)
  WaitTime(0.5)
  SetUnitDir(0, 1)
  WaitTime(0.5)
  MoveUnit(0, -0.4, 0, 0, true)
  WaitMoveUnit(0)
  SetUnitDir(0, 3)
  WaitTime(0.5)
  SetUnitDir(0, 0)
  WaitTime(0.5)
  MoveUnit(0, 0.2, 0, -0.1, true)
  SetUnitPos(local1.VISERUK, 0.1, 0.0078, -1.5)
  SetUnitPos(local1.LICIRU, -0.1, 0.0078, -1.5)
  WaitTime(0.5)
  SetMes(0)
  MoveUnit(local1.VISERUK, 0.1, 0, 0.9, true)
  WaitTime(0.5)
  MoveUnit(local1.LICIRU, -0.2, 0, 1.5, true)
  WaitMoveUnit(local1.VISERUK)
  WaitMoveUnit(local1.LICIRU)
  MoveUnit(local1.VISERUK, 0.15, 0, 0.8, true)
  WaitMoveUnit(local1.VISERUK)
  SetUnitDir(0, 1)
  MoveCameraToUnit(local1.VISERUK, 30)
  SetUnitDir(local1.VISERUK, 2)
  WaitTime(0.5)
  SetUnitDir(local1.VISERUK, 1)
  WaitTime(0.5)
  MoveUnit(local1.VISERUK, -0.1, 0, -0.1, true)
  MoveCameraToUnit(local1.VISERUK, 30)
  WaitTime(0.5)
  SetMes(1)
  MoveCameraBetween3(local1.VISERUK, local1.LICIRU, 0, 40)
  WaitTime(0.2)
  SetUnitDir(local1.VISERUK, 3)
  SetUnitDir(local1.LICIRU, 2)
  WaitTime(0.5)
  SetUnitDir(0, 0)
  SetMes(2)
  StartEmotion(0, 10)
  WaitTime(1.5)
  EndEmotion(0)
  WaitTime(0.5)
  MoveCameraToUnit(0, 30)
  WaitTime(0.5)
  SetMes(3)
  MoveCamera(40, -1.75, 0.0078, -0.75)
  WaitMoveCamera()
  WaitTime(1.5)
  MoveCameraToUnit(0, 40)
  WaitMoveCamera()
  CharCameraMode(0)
  WaitTime(0.5)
  SetMes(4)
  MoveUnit(0, -1.75, 0.0078, -0.75)
  WaitTime(0.2)
  MoveUnit(local1.VISERUK, -1.75, 0.0078, -0.85)
  WaitTime(0.2)
  MoveUnit(local1.LICIRU, -1.75, 0.0078, -0.65)
  WaitTime(0.3)
  Fadeout(true, false, 0, 60)
  WaitFade()
  UnloadMesData()
  ClearTalkInfo()
  OffGameFlag(4000)
  CharCameraMode(0)
  PlacePartyNearHero()
  ChangeCameraDist(136)
  DispExtraCharacter(true)
  ChangeMap(23, 1, 0)
  ChangeScript("/script/event/labo2_evt_001.lbn")
  return
end
