if GetQuestID() ~= -1 and GetQuestID() ~= 94 then
  ChangeScript("/script/sub04/sub_0094b.lbn")
  return
elseif CheckGameFlag(1885) == true then
  ChangeScript("/script/sub04/sub_0094b.lbn")
  return
else
  ChangeScript("/script/sub04/sub_0094c.lbn")
  return
end
