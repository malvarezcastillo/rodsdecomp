local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.Camera.X0 = 20
MapInfo.Camera.Z0 = -7.9
MapInfo.Camera.X1 = 2.9
MapInfo.Camera.Z1 = -20
local1 = 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 2.9,
  Y0 = -2,
  Z0 = -18,
  X1 = 2.7,
  Y1 = 2,
  Z1 = -15,
  Action = 0,
  MapType = 2,
  MapNo = 1,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 9.2,
  Y0 = -2,
  Z0 = -7.9,
  X1 = 11.2,
  Y1 = 2,
  Z1 = -7.7,
  Action = 0,
  MapType = 2,
  MapNo = 5,
  PosNo = -1
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 6.0626,
  Y = 0,
  Z = 4.7893
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 3,
  Y = 1,
  Z = 3
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 5,
  Y = 1,
  Z = 5
}
MapInfo.PosNum = local1
local1 = 1
MapInfo.FixNpcInfo[local1] = {
  ID = 7,
  Size = 2,
  Attr = 2,
  ScriptName = "/script/sub00/sub_0005a.lbn", -- Original bug: this file is not in the ROM
  X = 7.1462,
  Y = 0.0078,
  Z = -14.5962
}
MapInfo.FixNpcInfoNum = local1
SetFieldBgmNo(2)
