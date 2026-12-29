SetBgmVolume(0, 120)
Fadeout(true, true, 0, 60)
WaitFade()
DeleteAllEnemy()
LoadMesData("s0030g.msg")
do
  local local1 = {}

  local function PlacePartyNearHero() -- lines 1015-1077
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

  local function MoveCameraBetween(unit1, unit2, duration) -- lines 1081-1093
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    MoveCamera(duration, local1.ra, local1.rb, local1.rc + -0.25)
  end

  local local4 = LoadUnit(20, 28)
  local local5 = LoadUnit(20, 8)
  SetUnitPos(local4, -8.6155, 0.0078, -9.4331)
  SetUnitPos(local5, -8.8035, 0.0078, -9.4331)
  SetUnitPos(0, -9.1534, 0.0078, -9.1511)
  SetUnitDir(local4, 0)
  SetUnitDir(local5, 0)
  SetUnitDir(0, 2)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("マロン ", "Marlon　", "Marlon　", local4)
  RegistTalkInfoL("ジョシュア ", "Joshua　", "Joshua　", local5)
  OnGameFlag(4000)
  OnGameFlag(4004)
  HideParty(1, true)
  HideParty(2, true)
  local1.camera = GetCameraDist()
  ChangeCameraDist(130)
  EventCameraMode()
  MoveCameraBetween(0, local4, 1)
  Fadein(true, false, 60)
  WaitFade()
  PlayBgm(8)
  SetFieldBgmNo(8)
  WaitTime(1)
  SetMes(0)
  WaitTime(0.5)
  SetMes(1)
  WaitTime(0.5)
  SetMes(2)
  WaitTime(0.5)
  SetMes(3)
  WaitTime(0.5)
  StartAutoEmotion(0, 16, 1)
  PlaySe(55)
  WaitTime(1)
  SetMes(4)
  WaitTime(0.5)
  SetMes(5)
  WaitTime(0.5)
  SetUnitDir(local5, 1)
  SetMes(6)
  WaitTime(0.5)
  StartEmotion(local4, 15)
  SetMes(7)
  WaitTime(0.5)
  EndEmotion(local4)
  SetMes(8)
  WaitTime(0.5)
  StartAutoEmotion(local5, 0, 1)
  PlaySe(41)
  WaitTime(1)
  SetMes(9)
  WaitTime(0.5)
  SetMes(10)
  WaitTime(0.5)
  SetUnitDir(local5, 0)
  SetMes(11)
  WaitTime(0.5)
  SetMes(12)
  WaitTime(0.5)
  StartAutoEmotion(0, 16, 1)
  PlaySe(55)
  WaitTime(1)
  SetMes(13)
  WaitTime(0.5)
  SetMes(14)
  WaitTime(0.5)
  SetMes(15)
  WaitTime(0.5)
  StartAutoEmotion(0, 1, 1)
  PlaySe(54)
  WaitTime(1)
  SetMes(16)
  WaitTime(0.5)
  SetMes(17)
  WaitTime(0.5)
  SetMes(18)
  WaitTime(0.5)
  SetMes(19)
  WaitTime(0.5)
  SetMes(20)
  WaitTime(0.5)
  SetMes(21)
  WaitTime(0.5)
  StartAutoEmotion(local4, 6, 1)
  PlaySe(53)
  WaitTime(1)
  SetMes(22)
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetUnitPos(local4)
  CreateEffect(local1.x - 0.07, local1.y + 0.25, local1.z + 0.1, 2, 236)
  PlaySe(115, 60)
  WaitTime(1.4)
  AddItem(22, 16, 1)
  PlaySe(4, 127)
  SetMes(27)
  WaitTime(0.5)
  WaitTime(0.3)
  SetMes(23)
  WaitTime(0.5)
  SetMes(24)
  WaitTime(0.5)
  SetMes(25)
  WaitTime(0.5)
  SetMes(26)
  WaitTime(0.5)
  Fadeout(true, false, 0, 60)
  WaitFade()
  HideParty(1, false)
  HideParty(2, false)
  PlacePartyNearHero()
  ChangeCameraDist(local1.camera)
  WaitCameraDist()
  CharCameraMode(0)
  UnloadMesData()
  OnGameFlag(554)
  OffGameFlag(4004)
  OffGameFlag(4000)
  OffGameFlag(4006)
  OffGameFlag(4007)
  UnloadUnit(local4)
  UnloadUnit(local5)
  Fadein(true, true, 60)
  WaitFade()
end
